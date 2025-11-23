# 📘 Lightweight 3D Game Engine 설계 문서 (확장 보강판)

**C++14 / OpenGL / GLFW / spdlog / Actor 기반 / RenderElement 중심 구조**

---

# 1. 개요

이 엔진은 최소한의 복잡성으로 3D 게임을 빠르고 안정적으로 개발할 수 있게 하는 것을 목표로 한다.
Doom 스타일의 구조와 분위기를 노리지만 구현 방식은 정통 3D 파이프라인을 사용하며, 확장성을 중요하게 유지한다.

핵심 철학은 다음과 같다:

* **엔진은 게임 로직을 알지 못하고, 게임은 엔진 내부 구조에 의존하지 않는다**
* **Actor 중심의 명확한 월드 구조**
* **Draw() 호출 없이 Renderer가 렌더링 전체를 담당**
* **스마트 포인터 대신 명시적 Ownership 모델 유지**

---

# 2. 엔진 핵심 구조

## 2.1 모듈 구성

```
Engine
 ├─ Core
 ├─ Window
 ├─ Graphics
 ├─ Scene
 ├─ Resource
 └─ Math
Game
 ├─ Actors
 ├─ Levels
 ├─ Gameplay
 └─ Assets
```

각 모듈은 다음과 같은 역할을 가진다:

---

## 2.2 Core

### 구성 요소

* **Application**

  * 엔진 초기화/종료
  * 메인 루프 관리
* **Log (spdlog 기반)**

  * 컬러 콘솔 로그
  * 매크로로 간단한 호출 제공
* **Time**

  * 델타타임 계산
  * FPS 모니터링 가능

### Core의 의도

* 엔진 전체의 진입점
* 모든 시스템 초기화를 오케스트레이션
* 게임 루프의 흐름 유지

---

## 2.3 Window (GLFW 기반)

### 주요 기능

* 윈도우 생성
* 키보드/마우스 입력 처리
* 프레임버퍼 크기 변경 이벤트 처리
* 게임 상태에 독립적인 입력 시스템 구축

### 구조

* Window 클래스가 GLFW 핸들 소유
* Input 클래스는 Window와 분리되어 단순 폴링 API 제공

---

# 3. Graphics 시스템의 상세 구조

## 3.1 Renderer 중심 구조

Renderer는 모든 렌더링을 직접 수행하며 다음을 담당한다:

* RenderQueue 관리
* OpenGL 상태 제어
* 카메라/프로젝션 행렬 적용
* 드로우콜 실행

Renderer는 어느 객체도 소유하지 않는다.
오직 **RenderElement**를 받아서 OpenGL 호출을 수행한다.

---

## 3.2 RenderElement

RenderElement는 화면에 그려야 하는 단위 그래픽 정보를 묶은 구조체이다.

### 기본 구성:

```cpp
struct RenderElement
{
    Mesh* mesh;
    Texture* texture;
    ShaderProgram* shader;

    Mat4 worldMatrix;

    bool depthTest;
    bool transparent;
};
```

### RenderElement의 특징:

* Actor가 생성하지만 Renderer만 사용한다
* Actor는 OpenGL을 직접 만지지 않는다
* 한 프레임에 수백 개가 들어올 수 있음
* Renderer는 이를 기반으로 최적화된 순서로 그린다

---

## 3.3 RenderQueue

Renderer가 내부적으로 유지하는 RenderElement 큐

특징:

* 화면에 필요한 모든 요소가 담긴다
* 투명/불투명 요소를 구분
* Shader/Texture 기반으로 정렬 가능 (드로우콜 최적화)
* 프레임 끝마다 자동 clear

---

## 3.4 렌더링 처리 흐름

```
1) Scene이 Actor를 순회
2) Actor가 RenderElement 생성
3) Renderer::Submit() 호출
4) Renderer가 RenderQueue에 추가
5) Renderer::RenderAll()에서 일괄 처리
   - 상태 설정
   - 셰이더 바인딩
   - 메쉬 그리기
   - 텍스처 바인딩
6) RenderQueue clear
```

Actor는 렌더링에 전혀 관여하지 않으며 렌더 요청만 한다.

---

## 3.5 Renderer의 상태 관리

Renderer는 다음을 내부적으로 제어한다:

* Depth Test on/off
* Face Culling on/off
* Blend(Transparency) on/off
* 현재 사용 중인 Shader/Texture 상태
* ViewProjection Matrix

Actor에게 이러한 상태를 신경쓰게 하지 않는 것이 중요하다.

---

# 4. Scene & Actor 구조

## 4.1 Actor 구조

Actor는 게임 세계의 모든 개체를 나타낸다.

### 기본 구성

* Transform (position, rotation, scale)
* Update(float dt)
* SubmitRender(Renderer*)

### 역할 분리

Actor는 게임 로직만 담당한다.
그래픽 관련 동작은 오직 “렌더링 요청(RenderElement 제출)”뿐이다.

### Actor의 수명

* Scene/GameWorld가 소유자이며 명확히 delete 해준다
* Renderer는 pointer만 읽는다
* Actor 간 상호 참조는 raw pointer
* Lifecycle은 GameWorld의 책임 아래 명확하게 유지

---

## 4.2 Scene

### Scene의 역할

* Actor 목록 관리
* Actor update 호출
* RenderElement 수집 (CollectRenderElements)

### Scene이 하지 않는 것

* OpenGL 렌더링
* 로우 레벨 그래픽 접근
* 게임 로직 관여

Scene은 Actor의 오케스트레이터일 뿐이다.

---

# 5. Resource 시스템

## 5.1 ResourceManager 기본 개념

* Texture / Shader / Mesh는 ResourceManager가 소유
* 문자열 기반 identifier로 로드·조회
* 중복 로딩 방지
* 프로그램 종료 시 명시적으로 해제

## 5.2 장점

* Actor가 직접 파일 로딩을 하지 않음
* Renderer는 리소스의 수명에 관여하지 않음
* 전역적으로 안정적인 메모리 정책 유지

---

# 6. Math 시스템

## 6.1 주요 요소

* Vector2 / Vector3
* Matrix4 (glm 사용 권장)
* Transform

  * world matrix 계산
  * yaw/pitch/roll 기반 회전 관리

## 6.2 Transform → WorldMatrix 변환 흐름

```
position → rotation → scale → World Matrix
```

Renderer는 이 WorldMatrix를 shader uniform으로 전달한다.

---

# 7. Doom 스타일 구현 시의 응용 구조

## 7.1 Doom 스타일이지만 3D 구조 유지

* 실제 3D 월드
* 벽은 박스
* 바닥/천장은 plane
* 텍스처 포맷만 Doom 스타일
* 플레이어 시야를 제한하여 Doom 느낌 유지 가능

### 이유:

* 계단/복층/기울기 등 확장 수월
* AI, 물리, 라이트 등 확장 가능
* 렌더 파이프라인을 그대로 유지

## 7.2 Doom-style Level → 3D 월드 변환

```
TileMap
  → 벽/바닥/천장 Actor 생성
  → Actor.submitRender() → RenderElement
  → Renderer.RenderAll()
```

TileMap은 2D지만 구현은 3D 월드로 표현한다.

---

# 8. 엔진 내부 데이터 흐름 요약

전체 시스템 흐름을 간단하게 나타내면 다음과 같다:

```
[Application]
     ↓
 [Window] ← 입력 처리
     ↓
[Scene] ── Actor Update
     ↓
Actor.submitRender(Renderer)
     ↓
[Renderer] ← RenderElement 수집
     ↓
RenderQueue 정렬/처리
     ↓
OpenGL Draw
```

이 구조는 명확한 역할 분리를 제공하며 디버깅 및 유지보수가 용이하다.

---

# 🔚 결론

보강된 설계 문서는 다음과 같은 목표를 확실히 달성한다:

* Actor 중심의 단순하면서도 확장 가능한 월드 모델
* Draw() 호출을 하는 객체가 없는 순수 Renderer 기반 렌더링 시스템
* 스마트 포인터 없이도 안정적인 메모리 정책 유지
* Doom 스타일 게임부터 일반 3D 게임까지 확장 가능한 구조
* Renderer, Scene, Actor, ResourceManager 간 역할이 명확하게 분리됨

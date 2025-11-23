
# 🚀 Lightweight 3D Game Engine 개발 로드맵

**(C++14 / GLFW / OpenGL / spdlog / Actor 구조 / RenderElement 렌더링)**

---

# 1️⃣ 단계 1 — Core + Window 구축

### 📌 구현 작업

* CMake 프로젝트 기본 구성
* spdlog + 로그 매크로(Log.hpp) 구축
* Application 클래스 구현
* 엔진 초기화/종료 흐름 구성
* GLFW 윈도우 생성
* 입력 폴링 시스템 구축
* Time 클래스(델타타임) 구축

### ✔ 완료 기준

* 콘솔에 “Engine Initialized” 출력
* 검정 창 뜨고, ESC로 종료 가능
* 델타타임이 정상적으로 계산됨

---

# 2️⃣ 단계 2 — Graphics 기본 인프라 구축

### 📌 구현 작업

* GLAD 로딩
* ShaderProgram 클래스
* VAO/VBO/EBO 래퍼
* Mesh 클래스
* Texture 로더(stb_image)
* Camera + Projection 구현
* OpenGL 기본 상태 세팅(DepthTest 등)

### ✔ 완료 기준

* 화면에 삼각형 또는 텍스처 큐브 렌더링 성공
* 카메라 이동/회전 적용됨

---

# 3️⃣ 단계 3 — Renderer 핵심 구축

(RenderElement + RenderQueue 중심)

### 📌 구현 작업

* RenderElement 구조체 설계
* Renderer 클래스 설계
* Renderer::Submit(RenderElement) 구현
* Renderer::RenderAll() 구현

  * 큐 정렬
  * Shader/Texture 바인딩
  * Mesh 렌더
  * Clear + Swap
* OpenGL 상태 매니저 구현
* Draw() 기반 호출 제거 (완전한 Renderer 주도 렌더링)

### ✔ 완료 기준

* Actor 없이도 RenderElement만 제출하면 렌더링 가능
* RenderQueue가 자동으로 비워짐
* 렌더 순서/투명 처리 정상 작동

---

# 4️⃣ 단계 4 — Scene & Actor 구축

### 📌 구현 작업

* Actor 클래스

  * Transform
  * Update()
  * SubmitRender(Renderer*)
* Scene 클래스

  * Actor 배열 관리
  * UpdateActors()
  * CollectRenderElements()
* SceneManager 구축
* GameWorld가 Actor의 소유자 역할 맡도록 구조 완성

### ✔ 완료 기준

* Actor 하나 만들어서 움직이게 하고
  → RenderElement 제출 → Renderer가 렌더링
* Draw() 호출 없음
* Actor 생성~삭제 수명 관리가 안정적

---

# 5️⃣ 단계 5 — Resource 시스템 구축

### 📌 구현 작업

* ResourceManager 구현
* Texture/Shader/Mesh 캐싱
* ID로 로드/조회 가능
* 중복 리소스 로딩 방지
* Scene/Actor에서 ResourceManager 지정 사용

### ✔ 완료 기준

* 같은 텍스처 100번 로드 시 실제 로딩은 1번만 발생
* ResourceManager에서 명시적으로 해제 가능

---

# 6️⃣ 단계 6 — Doom 스타일 월드 시스템 구현

(정통 3D 기반의 타일맵 → 월드 변환)

### 📌 구현 작업

* 타일맵 로더(txt/json)
* 타일 기반 → 벽/바닥/천장 생성
* 플레이어 Actor 구현
* 벽 충돌 처리(AABB)
* RenderElement로 벽/바닥을 제출하는 WorldBuilder 구축

### ✔ 완료 기준

* Doom 형태의 1층짜리 맵을 돌아다닐 수 있음
* 충돌 처리 정상 작동
* 벽/바닥/천장이 RenderElement 기반으로 렌더링

---

# 7️⃣ 단계 7 — 게임 요소 확장

### 📌 구현 작업

* Enemy Actor
* Enemy AI(기본 추적 패턴)
* Projectile/Bullet Actor
* 총기 시스템
* 데미지 처리
* 게임 UI(HP, Ammo 등 기본 HUD)

### ✔ 완료 기준

* 플레이어/적/총기/아이템이 모두 돌아가는
  “최초 플레이 가능한 게임” 완성

---

# 8️⃣ 단계 8 — 품질 개선 및 확장

### 📌 선택적 구현 작업

* Sprite billboard 기반 Enemy 시각화
* Particle 시스템
* 포스트 프로세싱
* 사운드(miniaudio 등)
* 스카이박스
* 간단한 라이트/쉐이딩 개선

### ✔ 완료 기준

* 게임 환경이 Doom-like 분위기로 완성
* 엔진 구조는 확장 가능하게 유지됨

---

# 📌 전체 흐름 요약

```
Core → Graphics → Renderer → Actor/Scene → Resource → Level → Gameplay
```

초기 단계는 엔진 기반 구축에 집중하고,
구조가 안정되면 Doom 스타일의 게임 제작으로 넘어감.

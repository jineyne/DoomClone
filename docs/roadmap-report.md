# Lightweight 3D Game Engine 개발 로드맵 보고서

## 1. 개요

본 프로젝트는 C++14, GLFW, OpenGL, spdlog를 기반으로 한 경량 3D 게임 엔진과 Doom-like 게임 플레이 구현을 목표로 합니다.  
엔진은 Actor / Scene / Renderer / ResourceManager 구조를 중심으로 설계하며, 최종적으로 Doom 스타일의 1인칭 슈터 게임을 구동할 수 있는 수준의 기능을 제공하는 것을 지향합니다.

본 보고서는 `Core → Graphics → Renderer → Actor/Scene → Resource → Level → Gameplay`의 순서로 단계적 개발 로드맵을 정리한 것입니다.

---

## 2. 단계별 개발 로드맵

### 2.1 1단계: Core + Window 구축

- 목표  
  - 엔진의 최소 실행 루프와 윈도우, 로그, 시간 관리 등 “뼈대”를 구축하여 이후 모듈들이 의존할 공통 기반을 마련합니다.

- 핵심 구현 항목  
  - CMake 기반 프로젝트 기본 구성  
  - spdlog 및 `Log.hpp` 로그 래퍼 구축  
  - `DApplication` (또는 이에 준하는) 애플리케이션 클래스 구현  
  - 엔진 초기화 / 메인 루프 / 종료 절차 구성  
  - GLFW 윈도우 생성 및 기본 이벤트 루프  
  - 입력 처리 시스템(키보드, 마우스) 기초 구조 설계  
  - 시간 관리 클래스(Time 시스템) 및 `DeltaTime` 계산 로직 구현

- 완료 기준  
  - 콘솔에 “Engine Initialized” 또는 이에 준하는 로그 출력  
  - 검은 화면의 윈도우가 생성되며 ESC 키 입력 시 정상 종료  
  - 프레임별 `DeltaTime`이 안정적으로 계산 및 로깅

---

### 2.2 2단계: Graphics 기본 파이프라인 구축

- 목표  
  - OpenGL 렌더링의 최소 파이프라인(Shader, Mesh, Texture, Camera)을 구성하여 3D 오브젝트를 화면에 표시할 수 있는 상태를 만듭니다.

- 핵심 구현 항목  
  - GLAD 또는 유사 로더를 활용한 OpenGL 함수 로딩  
  - `DShaderProgram` 클래스 설계 및 컴파일/링크/유니폼 관리 기능  
  - VAO/VBO/EBO 버퍼 관리 구조  
  - `DMesh` 클래스 구현(정점/인덱스 버퍼 관리)  
  - `stb_image`를 이용한 Texture 로더 구현  
  - 카메라 클래스(뷰/프로젝션 행렬, 입력 기반 이동/회전)  
  - Depth Test 등 기본 OpenGL 상태 설정

- 완료 기준  
  - 화면에 하나 이상의 3D 큐브(또는 간단한 Mesh)가 렌더링  
  - 카메라 이동 및 회전이 입력에 따라 자연스럽게 작동  
  - 기본적인 조명/컬러링이 정상 동작(필요 최소한 수준)

---

### 2.3 3단계: Renderer 핵심 구축

- 목표  
  - 렌더링 로직을 `RenderElement` / RenderQueue / `DRenderer` 중심으로 재구조화하여, Actor/Scene 레벨에서 렌더링 세부 구현을 분리합니다.

- 핵심 구현 항목  
  - `RenderElement` 구조 설계(Shader, Mesh, Texture, Transform 등 렌더링에 필요한 데이터 캡슐화)  
  - `DRenderer` 클래스 설계  
    - `Submit(const RenderElement&)`  
    - `RenderAll()`  
  - `RenderAll()` 내 렌더링 파이프라인  
    - RenderQueue 정렬(Shader/Texture 묶음 단위 등)  
    - Shader/Texture 바인딩 및 상태 변경 최소화  
    - Mesh Draw 호출  
    - 프레임 버퍼 Clear + Swap  
  - OpenGL 상태 매니저(상태 변경 최소화 및 일관성 유지)  
  - 기존 Draw 호출을 Renderer 중심 구조로 이관

- 완료 기준  
  - Actor 또는 Scene이 제출한 `RenderElement`들을 Renderer가 일괄 렌더링  
  - 매 프레임 RenderQueue가 관리·비워지며 메모리 누수 및 상태 꼬임이 없음  
  - 렌더 순서, 상태 전환 등이 시각적으로 문제 없이 동작

---

### 2.4 4단계: Scene & Actor 시스템 구축

- 목표  
  - 게임 월드를 구성하는 Actor와 이를 관리하는 Scene/SceneManager 구조를 마련하여, 게임 로직과 렌더링을 체계적으로 분리합니다.

- 핵심 구현 항목  
  - `AActor` 기본 클래스  
    - Transform(위치/회전/스케일)  
    - `Update(float DeltaTime)`  
    - `SubmitRender(DRenderer *Renderer)`  
  - `DScene` 클래스  
    - Actor 컨테이너(배열/벡터 등) 관리  
    - `UpdateActors()`를 통한 매 프레임 Actor 업데이트  
    - `CollectRenderElements()`를 통한 렌더 요소 수집  
  - SceneManager  
    - 현재 활성 Scene 전환, 로딩/언로딩 관리  
  - GameWorld  
    - Actor 생성/소멸 및 라이프사이클 관리 역할 위임 구조 설계

- 완료 기준  
  - 새로운 Actor를 추가하면 Scene을 통해 자동으로 업데이트 및 렌더링 참여  
  - 직접적인 `Draw()` 호출 없이 Actor → Scene → Renderer 흐름으로 렌더링 처리  
  - Actor 생성부터 파괴까지 수명 관리가 일관되게 이뤄짐

---

### 2.5 5단계: Resource 시스템 구축

- 목표  
  - Texture, Shader, Mesh 등 자원을 중앙에서 관리하여, 중복 로딩을 방지하고 수명 관리를 명확히 합니다.

- 핵심 구현 항목  
  - `ResourceManager` 구현  
    - Texture/Shader/Mesh 캐싱  
    - ID 또는 경로 기반 로드/조회 인터페이스  
  - 동일 리소스에 대한 중복 로딩 방지 메커니즘  
  - Scene/Actor 측에서 직접 로딩하지 않고 `ResourceManager`를 통해 리소스를 획득하도록 구조 정리  
  - 필요 시 명시적인 해제/정리 API 제공

- 완료 기준  
  - 동일 파일을 여러 번 요청하더라도 실제 디스크/GL 로드는 1회만 발생  
  - ResourceManager를 통해 리소스 수명과 의존성이 관리됨  
  - 리소스 누수 및 이중 해제 문제가 발생하지 않음

---

### 2.6 6단계: Doom 스타일 레벨 시스템 구축

- 목표  
  - 텍스트/JSON 기반 레벨 데이터를 읽어와 Doom-like 1층 구조 맵을 생성하고, 플레이어가 충돌을 감안하여 이동할 수 있도록 합니다.

- 핵심 구현 항목  
  - 텍스트 또는 JSON 레벨 파일 포맷 정의 및 로더 구현  
  - 타일/그리드 기반 벽, 바닥, 천장 지오메트리 생성 로직  
  - `APlayer` Actor 구현(입력 기반 이동, 카메라 제어)  
  - AABB(축 정렬 바운딩 박스) 기반 충돌 처리  
  - 레벨 데이터에서 `RenderElement`를 구성하여 Renderer에 전달하는 WorldBuilder 구성

- 완료 기준  
  - 단층 Doom-like 맵에서 플레이어가 자유롭게 이동 가능  
  - 벽/장애물과의 충돌이 자연스럽고, 뚫고 지나가지 않음  
  - 바닥/천장/벽이 `RenderElement` 기반으로 Renderer에서 일관되게 렌더링

---

### 2.7 7단계: 게임 플레이 요소 확장

- 목표  
  - 적, 총기, 탄환, 데미지 시스템 및 기본 HUD를 추가하여 “게임으로서의 형태”를 완성합니다.

- 핵심 구현 항목  
  - `AEnemy` Actor 및 적 AI(기본 추적 패턴)  
  - Projectile/Bullet Actor(탄환 이동, 수명, 충돌 처리)  
  - 총기 시스템(발사 입력, 탄환 스폰, 재장전 또는 탄약 관리 등)  
  - 데미지 처리 및 체력 시스템(플레이어/적)  
  - 게임 UI/HUD(HP, Ammo 등 기본 정보 표시)

- 완료 기준  
  - 플레이어, 적, 총기, 탄환이 상호작용하여 게임 플레이 루프를 형성  
  - 적을 공격/처치하고, 피격 시 체력이 감소하는 등 기본 전투 흐름이 동작  
  - HUD를 통해 현재 상태(체력, 탄약 등)를 직관적으로 확인 가능

---

### 2.8 8단계: 퀄리티 및 연출 개선

- 목표  
  - 그래픽/사운드/연출 요소를 추가하여 Doom-like 분위기를 강화하고, 엔진 구조를 확장 가능한 수준으로 다듬습니다.

- 핵심 구현 항목  
  - Sprite billboard 기반 Enemy 렌더링(적이 항상 카메라를 향하는 2D 스프라이트)  
  - 파티클 시스템(피격, 폭발, 연기 등 효과)  
  - 포스트 프로세싱(간단한 컬러 보정, 블룸 등 필요 시)  
  - miniaudio 등을 활용한 사운드 시스템 구축(BGM, 효과음)  
  - 카메라 흔들림(피격 또는 발사 시)  
  - 적/플레이어 AI 및 이동 패턴의 간단한 개선

- 완료 기준  
  - 전체적인 비주얼·연출이 Doom-like 분위기에 가까운 수준  
  - 사운드와 이펙트가 결합되어 몰입감 있는 플레이 제공  
  - 엔진 구조가 후속 기능 추가 및 최적화에 적합한 형태로 정리

---

## 3. 전체 개발 흐름 요약 및 향후 계획

본 로드맵은 다음 순서로 개발을 진행하는 것을 전제로 합니다.

- `Core → Graphics → Renderer → Actor/Scene → Resource → Level → Gameplay → Quality`

초기 단계에서는 엔진 기반(Core, Graphics, Renderer, Scene/Actor, Resource)에 집중하여 구조를 안정화하고,  
이후 Doom-like 레벨(6단계)과 gameplay 요소(7단계)를 통해 “게임으로서의 완성도”를 확보합니다.  
마지막으로 연출 및 퀄리티(8단계)를 개선하여 플레이 경험을 강화합니다.

향후에는 각 단계 완료 시점마다  
- 실제 구현 현황(완료/진행/보류),  
- 기술적 이슈 및 리스크,  
- 다음 단계 착수 조건  
을 정리하여 본 로드맵을 주기적으로 갱신하는 것을 권장드립니다.


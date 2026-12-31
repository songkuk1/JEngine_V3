# JEngine

C++20과 Direct3D 11로 만드는 게임 엔진이다. 언리얼 엔진(UE)의 구조와 이름을 따라가며 직접 구현한다.

이 파일은 다른 PC에서 작업을 이어받기 위한 문서다. 단계가 끝나면 "현재 상태"와 "다음 할 일"을 갱신한다.

## 작업 규칙

* 답변은 한국어 `~한다.` 체로 쓴다. 약어가 처음 나오면 풀네임과 유래를 함께 쓴다.
* 코드는 사용자가 직접 작성한다. 수정이나 작성을 명시적으로 지시했을 때만 파일을 바꾼다. 질문에는 설명으로 답한다.
* 개념은 비유 없이 정의 → 식 → 숫자로 설명한다. 이유를 설명할 때는 그렇게 하지 않으면 벌어지는 일도 보인다.
* 이해가 맞는지 물으면 "맞다" 또는 "틀리다"를 먼저 말한다.
* 새 클래스를 제안할 때는 목적, 관계(소유 또는 참조), 근거를 밝힌다.
* 설계는 UE 방식을 먼저 추천하고 대응하는 UE 클래스 이름을 적는다.
* 커밋과 PR에 AI 공동 작성자나 생성 표시를 넣지 않는다. 커밋 형식은 `feat(rhi): 한국어 설명`이다.

## 빌드와 실행

* 필요한 것: Visual Studio 2026의 "C++를 사용한 데스크톱 개발"
* `JEngine/GenerateProjects.bat`을 실행하면 premake가 `JEngine/JEngine.slnx`를 만든다. 솔루션과 프로젝트 파일은 저장소에 없다.
* **파일을 추가, 이동, 삭제하면 다시 실행한다.**
* `JEngine.dll`(엔진)과 `JEngineEditor.exe`(진입점)가 `JEngine/Binaries/<Config>`에 만들어진다.
* 셰이더 경로는 작업 디렉터리 `JEngine/JEngineEditor` 기준이다(`../JEngine/Engine/Shaders/...`). Visual Studio에서 실행하면 맞고, exe를 직접 실행하면 셰이더를 찾지 못한다.

## 구조

엔진 모듈은 `JEngine/JEngine/Engine/Source/Runtime/<모듈>/{Public,Private}`에 있고, 에디터는 `JEngine/JEngineEditor/Source`에 있다. 각 모듈의 `Public`은 추가 포함 디렉터리로 자동 등록되고, DLL 밖에서 쓰는 것에는 `<모듈>_API`를 붙인다.

| 모듈 | 역할 |
|---|---|
| Core | 수학, 컨테이너 |
| CoreUObject | `UObject` |
| Engine | 월드, 레벨, 액터, 컴포넌트, 씬 |
| RHI | 그래픽 API와 무관한 추상 타입 (`FDynamicRHI`, `FRHI...`) |
| D3D11RHI | RHI의 D3D11 구현 (`FD3D11...`) |
| Launch | `FEngineLoop` |

## 설계 결정

* **RHI(Render Hardware Interface) 계층을 유지한다.** D3D 타입은 D3D11RHI 안에서만 쓰고, 렌더러와 에디터는 `GDynamicRHI`로만 그린다.
* **`RHICreate...`가 돌려준 객체는 받은 쪽이 소유하고 `delete`한다.** 모두 `RHIExit()` 전에 지워야 한다. `FEngineLoop::Exit()`가 `GEngine`을 먼저 지우므로, 엔진의 소멸자에서 지우면 된다.
* **월드와 렌더러는 `FSceneInterface`로 나눈다.** `UWorld`가 `FSceneInterface`를 소유하고 구현은 `FScene`이다.
* **카메라:** `FViewportCameraTransform`(위치, 회전) ← `FEditorViewportClient`(FOV, Near/Far, `CalcSceneView`) ← `UEditorEngine`. `FSceneView`는 프레임마다 만드는 값이다.
* **타입 선언:** `FRHI...`는 `class`로 선언한다. 전방 선언과 `struct`/`class`가 다르면 MSVC에서 LNK2001이 난다.

### 수학 규약

* 왼손 좌표계, X 앞, Y 오른쪽, Z 위
* 행렬은 row-major, 행 벡터 규약이다. `v' = v * World * View * Projection`
* `FRotator`는 도 단위다. FOV는 UE처럼 가로 화각이다.
* NDC의 깊이는 0(near) ~ 1(far)이고, 화면에서 시계 방향이 앞면이다.
* `FQuat::ToMatrix`는 Y축 +90°에서 앞 방향이 아래로 간다. `FRotator`를 `FQuat`으로 바꿀 때 Pitch와 Roll의 부호를 뒤집어야 한다.

## 현재 상태

* 창 생성, D3D11 장치, 스왑체인, 화면 지우기
* 버텍스 버퍼, 셰이더 컴파일(`CompileShaderFromFile`), 정점 구성, PSO(Pipeline State Object)
* `RHISetGraphicsPipelineState`, `RHISetStreamSource`, `RHIDrawPrimitive`
* **NDC 좌표로 적은 주황색 삼각형이 나온다.** 버퍼, 셰이더, PSO는 임시로 `UEditorEngine`이 소유한다.
* `CalcSceneView`로 만든 `ViewProjectionMatrix`는 아직 셰이더에 넘기지 않는다.

## 다음 할 일: 큐브 하나 띄우기

1. 상수 버퍼(`FRHIUniformBuffer`)로 `ViewProjectionMatrix`를 셰이더에 넘긴다. HLSL에서는 `row_major`로 선언하고 `mul(벡터, 행렬)`로 곱한다.
2. 카메라를 고정한다: 위치 (-4, -3, 3), Pitch -31°, Yaw 37°. 원점에 두면 큐브 안에 들어가 뒷면만 보이므로 아무것도 나오지 않는다. 카메라 이동 입력은 나중에 한다.
3. 인덱스 버퍼와 `RHIDrawIndexedPrimitive`로 한 변이 2인 큐브를 그린다. 면이 구분되도록 위치를 색으로 쓴다.

그다음 순서:

1. 깊이 버퍼 (물체가 두 개 이상이면 필요하다)
2. `UStaticMesh`, `FStaticMeshSceneProxy`, `FSceneRenderer`로 그리기 코드 옮기기
3. 카메라 이동 입력
4. 머티리얼, `FMeshDrawCommand`와 정렬, 컬링

## 미뤄 둔 문제

RHI와 창:

* `WM_SIZE`에서 `FRHIViewport::Resize`를 부르지 않는다. 연결할 때 크기가 0인 경우(최소화)도 막아야 한다. `CalcSceneView`가 세로 크기로 나눈다.
* `FD3D11Viewport::Present`가 `bVSync`를 무시하고 항상 1을 넘긴다.
* `Main.cpp`의 `hWnd` 검사가 엔진 초기화보다 뒤에 있다.
* `D3D11DynamicRHI.h`의 `RHIBeginDrawingViewport`, `RHIEndDrawingViewport`, `RHICreateBuffer`에 `override`가 없다.
* `FRHIUniformBuffer`가 빈 `struct`다. 구현할 때 `class`로 바꾼다.
* `D3D11Buffer.h`, `D3D11VertexShader.h`, `D3D11PixelShader.h`는 D3D11RHI 안에서만 쓰므로 `Private`으로 옮긴다.

Engine 모듈 (프록시로 그리기 전에 해결한다):

* `AActor::RegisterAllComponents`의 반복문이 비어 있다.
* `UPrimitiveComponent::CreateSceneProxy`가 `virtual`이 아니고 `nullptr`을 반환한다. `FScene::AddPrimitive`는 `nullptr`을 검사하지 않아서, 지금 컴포넌트를 등록하면 크래시가 난다.
* `UActorComponent`의 `CreateRenderState`, `DestroyRenderState`가 순수 가상이다. 렌더링하지 않는 컴포넌트를 위해 빈 함수로 바꾼다.
* 상속해서 쓰는 클래스들의 `virtual` 소멸자를 확인한다.
* `Public/Components`에 있는 cpp 두 개를 `Private/Components`로 옮긴다.
* 파일 이름 `SkeletalMeshCompoonent.h`의 오타를 고친다.
* `FTransform::Scale3D`의 기본값을 1로 둔다.

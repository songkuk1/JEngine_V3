#include "EditorEngine.h"
#include "Engine/EngineTypes.h"
#include "Engine/World.h"
#include "DynamicRHI.h"

UEditorEngine::~UEditorEngine()
{
}

void UEditorEngine::Init()
{
	FWorldContext& InitialWorldContext = CreateNewWorldContext(EWorldType::Editor);

	InitialWorldContext.SetWorld(UWorld::CreateWorld(EWorldType::Editor));

	//일단 뷰포트 1개만
	Viewport = GDynamicRHI->RHICreateViewport(WindowHandle, Width, Height);
}

void UEditorEngine::Tick(float deltaTime)
{
	for(auto& e : WorldContexts)
	{
		



	}


	//렌더링
	DrawViewports();
}

void UEditorEngine::DrawViewports()
{
	//viewport가 여러개면 for문
	GDynamicRHI->RHIBeginDrawingViewport(Viewport);
	//클리어
	const float Color[4] = { 0.1f, 0.2f, 0.4f, 1.0f };
	GDynamicRHI->RHIClearViewport(Viewport, Color);

	GDynamicRHI->RHIEndDrawingViewport(Viewport);

}

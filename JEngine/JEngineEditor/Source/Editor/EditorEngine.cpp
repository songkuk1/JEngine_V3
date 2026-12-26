#include "EditorEngine.h"
#include "Engine/EngineTypes.h"
#include "Engine/World.h"
#include "DynamicRHI.h"
#include "D3D11ShaderCompiler.h"

UEditorEngine::~UEditorEngine()
{
	delete VertexBuffer;
	delete PipelineState;
	delete VertexDeclaration;
	delete PixelShader;
	delete VertexShader;

}

void UEditorEngine::Init()
{
	FWorldContext& InitialWorldContext = CreateNewWorldContext(EWorldType::Editor);

	InitialWorldContext.SetWorld(UWorld::CreateWorld(EWorldType::Editor));

	//일단 뷰포트 1개만
	Viewport = GDynamicRHI->RHICreateViewport(WindowHandle, Width, Height);

	//삼각형 하나. NDC 좌표이고, 화면에서 시계 방향이 앞면이다
	const float Vertices[] =
	{
		 0.0f,  0.5f, 0.0f,
		 0.5f, -0.5f, 0.0f,
		-0.5f, -0.5f, 0.0f,
	};
	VertexBuffer = GDynamicRHI->RHICreateBuffer(Vertices, sizeof(Vertices), sizeof(float) * 3, EBufferUsage::Vertex);

	const wchar_t* ShaderPath = L"../JEngine/Engine/Shaders/DefaultShader.hlsl";

	TArray<uint8> VSCode, PSCode;

	if (CompileShaderFromFile(ShaderPath, "mainVS", "vs_5_0", VSCode) &&
		CompileShaderFromFile(ShaderPath, "mainPS", "ps_5_0", PSCode))
	{
		VertexShader = GDynamicRHI->RHICreateVertexShader(VSCode.data(), VSCode.size());
		PixelShader = GDynamicRHI->RHICreatePixelShader(PSCode.data(), PSCode.size());

		VertexDeclaration = GDynamicRHI->RHICreateVertexDeclaration({
	{ "POSITION", 0, EVertexElementType::Float3 },
			});

		FGraphicsPipelineStateInitializer Initializer;
		Initializer.VertexDeclaration = VertexDeclaration;
		Initializer.VertexShader = VertexShader;
		Initializer.PixelShader = PixelShader;
		PipelineState = GDynamicRHI->RHICreateGraphicsPipelineState(Initializer);
	}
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
	FSceneView View = ViewportClient.CalcSceneView(Viewport->GetSizeX(), Viewport->GetSizeY());

	if (PipelineState && VertexBuffer)
	{
		GDynamicRHI->RHISetGraphicsPipelineState(PipelineState);
		GDynamicRHI->RHISetStreamSource(0, VertexBuffer);
		GDynamicRHI->RHIDrawPrimitive(0, 1);
	}

	GDynamicRHI->RHIEndDrawingViewport(Viewport);

}

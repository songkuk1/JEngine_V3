#pragma once
#include "Engine/Engine.h"
#include "Engine/WorldContext.h"
#include "Containers/Containers.h"
#include "EditorViewportClient.h"
#include "RHIResources.h"


//에디터용 엔진

class FRHIViewport;

class UEditorEngine : public UEngine
{
public:
	UEditorEngine(void* InWindowHandle, uint32_t InWidth, uint32_t InHeight)
		: WindowHandle(InWindowHandle), Width(InWidth), Height(InHeight) {
	}
	virtual ~UEditorEngine() override;
	// Init, Tick
	virtual void Init() override;
	virtual void Tick(float deltaTime) override;
	
private:
	void* WindowHandle = nullptr;    
	uint32_t Width = 0;
	uint32_t Height = 0;
	FEditorViewportClient ViewportClient;

	FRHIVertexShader* VertexShader = nullptr;
	FRHIPixelShader* PixelShader = nullptr;
	FRHIVertexDeclaration* VertexDeclaration = nullptr;    // 추가
	FRHIGraphicsPipelineState* PipelineState = nullptr;    // 추가
	FRHIBuffer* VertexBuffer = nullptr;


	virtual void DrawViewports() override;
};
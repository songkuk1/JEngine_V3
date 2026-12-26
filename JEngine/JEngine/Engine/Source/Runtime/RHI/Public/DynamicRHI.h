#pragma once
#include "RHIDefinitions.h"
#include "Containers/Array.h"
#include <cstdint>


class FRHIViewport;
class FRHIBuffer;
class FRHIVertexShader;
class FRHIPixelShader;
class FRHIVertexDeclaration;
class FRHIGraphicsPipelineState;
struct FVertexElement;
struct FGraphicsPipelineStateInitializer;

class RHI_API FDynamicRHI
{

public:
	virtual ~FDynamicRHI() {}
	virtual void Init() = 0;
	virtual void Shutdown() = 0;
	virtual FRHIViewport* RHICreateViewport(void* WindowHandle, uint32_t W, uint32_t H) = 0;

	virtual void RHIBeginDrawingViewport(FRHIViewport* InViewport) = 0;
	virtual void RHIEndDrawingViewport(FRHIViewport* InViewport) = 0;
	virtual void RHIClearViewport(FRHIViewport* InViewport, const float Color[4]) = 0;

	virtual FRHIBuffer* RHICreateBuffer(const void* Data, uint32_t Size, uint32_t Stride, EBufferUsage Usage) = 0;

	virtual FRHIVertexShader* RHICreateVertexShader(const void* Code, size_t Size) = 0;
	virtual FRHIPixelShader* RHICreatePixelShader(const void* Code, size_t Size) = 0;

	virtual FRHIVertexDeclaration* RHICreateVertexDeclaration(const TArray<FVertexElement>& Elements) = 0;
	virtual FRHIGraphicsPipelineState* RHICreateGraphicsPipelineState(const FGraphicsPipelineStateInitializer& Initializer) = 0;

	// 그리기. 앞의 두 함수로 상태를 설정한 뒤 RHIDrawPrimitive를 부른다 (UE에서는 IRHICommandContext에 있다)
	virtual void RHISetGraphicsPipelineState(FRHIGraphicsPipelineState* InPipelineState) = 0;
	virtual void RHISetStreamSource(uint32_t Slot, FRHIBuffer* InVertexBuffer) = 0;
	virtual void RHIDrawPrimitive(uint32_t FirstVertex, uint32_t NumPrimitives) = 0;
};

extern RHI_API FDynamicRHI* GDynamicRHI;
RHI_API void RHIInit();
RHI_API void RHIExit();

//어떤 FDynamicRHI을 상속받은 클래스를 new 할지를 결정해주는 함수
FDynamicRHI* PlatformCreateDynamicRHI();

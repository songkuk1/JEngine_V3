#pragma once
#include "DynamicRHI.h"
#include <wrl/client.h>
#include <d3d11.h>
#include <dxgi.h>
#include <d3dcompiler.h>

using Microsoft::WRL::ComPtr;

class FRHIViewport;

class FD3D11DynamicRHI : public FDynamicRHI
{
public:
	virtual void Init() override;
	virtual void Shutdown() override;

	ID3D11Device*        GetDevice()  const { return Device.Get(); }
	ID3D11DeviceContext* GetContext() const { return Context.Get(); }
	IDXGIFactory1*       GetFactory() const { return DXGIFactory.Get(); }

	virtual void RHIBeginDrawingViewport(FRHIViewport* InViewport);
	virtual void RHIEndDrawingViewport(FRHIViewport* InViewport);
	virtual void RHIClearViewport(FRHIViewport* InViewport, const float Color[4]) override;
	virtual FRHIBuffer* RHICreateBuffer(const void* Data, uint32_t Size, uint32_t Stride, EBufferUsage Usage);

	virtual FRHIVertexShader* RHICreateVertexShader(const void* Code, size_t Size) override;
	virtual FRHIPixelShader* RHICreatePixelShader(const void* Code, size_t Size) override;

	virtual FRHIVertexDeclaration* RHICreateVertexDeclaration(const TArray<FVertexElement>& Elements) override;
	virtual FRHIGraphicsPipelineState* RHICreateGraphicsPipelineState(const FGraphicsPipelineStateInitializer& Initializer) override;

	virtual void RHISetGraphicsPipelineState(FRHIGraphicsPipelineState* InPipelineState) override;
	virtual void RHISetStreamSource(uint32_t Slot, FRHIBuffer* InVertexBuffer) override;
	virtual void RHIDrawPrimitive(uint32_t FirstVertex, uint32_t NumPrimitives) override;


private:
	ComPtr<IDXGIFactory1>       DXGIFactory;
	ComPtr<IDXGIAdapter1>       Adapter;
	ComPtr<ID3D11Device>        Device;
	ComPtr<ID3D11DeviceContext> Context;
	D3D_FEATURE_LEVEL           FeatureLevel = D3D_FEATURE_LEVEL_11_0;

	// 마지막에 설정한 PSO의 도형 종류. RHIDrawPrimitive에서 정점 수를 계산할 때 쓴다
	D3D11_PRIMITIVE_TOPOLOGY    PrimitiveTopology = D3D11_PRIMITIVE_TOPOLOGY_UNDEFINED;

	virtual FRHIViewport* RHICreateViewport(void* WindowHandle, uint32_t SizeX, uint32_t SizeY) override;

};

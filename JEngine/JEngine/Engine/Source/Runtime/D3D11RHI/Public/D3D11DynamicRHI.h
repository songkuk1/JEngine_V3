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

private:
	ComPtr<IDXGIFactory1>       DXGIFactory;
	ComPtr<IDXGIAdapter1>       Adapter;
	ComPtr<ID3D11Device>        Device;
	ComPtr<ID3D11DeviceContext> Context;
	D3D_FEATURE_LEVEL           FeatureLevel = D3D_FEATURE_LEVEL_11_0;

	virtual FRHIViewport* RHICreateViewport(void* WindowHandle, uint32_t SizeX, uint32_t SizeY) override;

};

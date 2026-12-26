#pragma once
#include "RHIResources.h"
#include <d3d11.h>
#include <dxgi.h>
#include <d3dcompiler.h>
#include <wrl/client.h>

class FD3D11DynamicRHI;

using Microsoft::WRL::ComPtr;

class FD3D11Viewport : public FRHIViewport
{
public:
	FD3D11Viewport(FD3D11DynamicRHI* InRHI, HWND InWindowHandle, uint32_t InWidth, uint32_t InHeight);
	virtual ~FD3D11Viewport() override;

	virtual void Resize(uint32_t InWidth, uint32_t InHeight) override;
	virtual void Present(bool bVSync) override;
	
	ID3D11RenderTargetView* GetBackBufferRTV() const { return BackBufferRTV.Get(); }

	virtual uint32_t GetSizeX() const override { return SizeX; }
	virtual uint32_t GetSizeY() const override { return SizeY; }


private:
	void CreateBackBufferResources();

	ComPtr<IDXGISwapChain> Swapchain;
	ComPtr<ID3D11Texture2D> Backbuffer;
	ComPtr<ID3D11RenderTargetView> BackBufferRTV;

	//자원 생성용 RHI, 참조만함
	FD3D11DynamicRHI* RHI = nullptr;
	HWND WindowHandle = nullptr;

	uint32_t SizeX = 0;
	uint32_t SizeY = 0;

};

#include "D3D11Viewport.h"
#include "D3D11DynamicRHI.h"

FD3D11Viewport::FD3D11Viewport(FD3D11DynamicRHI* InRHI, HWND InWindowHandle, uint32_t InWidth, uint32_t InHeight) 
	: SizeX(InWidth), 
	SizeY(InHeight),
	RHI(InRHI),
	WindowHandle(InWindowHandle)
{
	ID3D11Device* Device = RHI->GetDevice();
	IDXGIFactory1* Factory = RHI->GetFactory();


	DXGI_SWAP_CHAIN_DESC Desc = {};
	Desc.BufferDesc.Width = SizeX;
	Desc.BufferDesc.Height = SizeY;
	Desc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	Desc.SampleDesc.Count = 1;

	Desc.SampleDesc.Quality = 0;
	Desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;

	Desc.BufferCount = 2;

	Desc.OutputWindow = WindowHandle;
	Desc.Windowed = TRUE;

	HRESULT hr = Factory->CreateSwapChain(Device, &Desc, Swapchain.GetAddressOf());

	if (FAILED(hr))
	{
		MessageBoxW(nullptr, L"CreateSwapChain 실패", L"D3D11RHI", MB_OK | MB_ICONERROR);
		return;
	}

	//만든 스왑체인으로 백버퍼 설정
	CreateBackBufferResources();

}

void FD3D11Viewport::CreateBackBufferResources()
{
	Swapchain->GetBuffer(0, IID_PPV_ARGS(Backbuffer.GetAddressOf()));
	RHI->GetDevice()->CreateRenderTargetView(Backbuffer.Get(), nullptr, BackBufferRTV.GetAddressOf());
}

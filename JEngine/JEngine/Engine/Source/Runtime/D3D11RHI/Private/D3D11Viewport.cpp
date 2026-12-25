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

	Factory->MakeWindowAssociation(WindowHandle, DXGI_MWA_NO_ALT_ENTER);


	DXGI_SWAP_CHAIN_DESC Desc = {};
	Desc.BufferDesc.Width = SizeX;
	Desc.BufferDesc.Height = SizeY;
	Desc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	Desc.SampleDesc.Count = 1;
	Desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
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

FD3D11Viewport::~FD3D11Viewport()
{
	if (Swapchain)
	{
		Swapchain->SetFullscreenState(FALSE, nullptr);
	}

	//파이프라인에서 이 뷰포트의 RTV를 뗀다
	if (RHI && RHI->GetContext())
	{
		RHI->GetContext()->OMSetRenderTargets(0, nullptr, nullptr);
	}

	BackBufferRTV.Reset();
	Backbuffer.Reset();
	Swapchain.Reset();

}

void FD3D11Viewport::Resize(uint32_t InWidth, uint32_t InHeight)
{
	BackBufferRTV.Reset();
	Backbuffer.Reset();

	RHI->GetContext()->OMSetRenderTargets(0, nullptr, nullptr);
	
	Swapchain->ResizeBuffers(0, InWidth, InHeight, DXGI_FORMAT_UNKNOWN, 0);

	CreateBackBufferResources();

	SizeX = InWidth;
	SizeY = InHeight;
}

void FD3D11Viewport::Present(bool bVSync)
{
	if (!Swapchain)
		return;
	//첫 번째 인자(SyncInterval): 1이면 모니터 주사율에 맞춰 표시, 0이면 기다리지 않음
	HRESULT hr = Swapchain->Present(1,0);

	if (FAILED(hr))
	{
		
	}
}



void FD3D11Viewport::CreateBackBufferResources()
{
	Swapchain->GetBuffer(0, IID_PPV_ARGS(Backbuffer.GetAddressOf()));
	RHI->GetDevice()->CreateRenderTargetView(Backbuffer.Get(), nullptr, BackBufferRTV.GetAddressOf());
}

#include "D3D11DynamicRHI.h"
#include "D3D11Viewport.h"

void FD3D11DynamicRHI::Init()
{
    //DXGI 팩토리 생성 -> 어댑터(GPU) 고르기
    HRESULT hr = CreateDXGIFactory1(IID_PPV_ARGS(DXGIFactory.GetAddressOf()));
    //디버깅 클래스 만들기
    if (FAILED(hr)) { /* 치명적 에러 처리 */ return; }

    // 소프트웨어 어댑터를 건너뛰고 첫 하드웨어 GPU 선택
    for (UINT i = 0; ; ++i)
    {
        ComPtr<IDXGIAdapter1> Candidate;
        if (DXGIFactory->EnumAdapters1(i, Candidate.GetAddressOf()) == DXGI_ERROR_NOT_FOUND)
            break;

        DXGI_ADAPTER_DESC1 Desc;
        Candidate->GetDesc1(&Desc);
        if (Desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE)
            continue;

        Adapter = Candidate;
        break;
    }

    // 2. 생성 플래그
    UINT Flags = 0;
#if defined(_DEBUG)
    Flags |= D3D11_CREATE_DEVICE_DEBUG;   // 디버그 레이어: 잘못된 API 사용을 출력 창에 알려 줌
#endif

    // 3. 요청할 Feature Level (높은 것부터)
    const D3D_FEATURE_LEVEL Levels[] =
    {
        D3D_FEATURE_LEVEL_11_1,
        D3D_FEATURE_LEVEL_11_0,
    };

    // 4. Device + Immediate Context 생성
    hr = D3D11CreateDevice(
        Adapter.Get(),                                              // 고른 GPU (nullptr이면 기본 GPU)
        Adapter ? D3D_DRIVER_TYPE_UNKNOWN : D3D_DRIVER_TYPE_HARDWARE,
        nullptr,                                                    // 소프트웨어 래스터라이저 DLL (안 씀)
        Flags,
        Levels, _countof(Levels),
        D3D11_SDK_VERSION,
        Device.GetAddressOf(),
        &FeatureLevel,                                              // 실제로 얻은 Feature Level
        Context.GetAddressOf());

    // 디버그 레이어가 설치되지 않은 PC면 플래그를 빼고 다시 시도
    if (hr == DXGI_ERROR_SDK_COMPONENT_MISSING && (Flags & D3D11_CREATE_DEVICE_DEBUG))
    {
        Flags &= ~D3D11_CREATE_DEVICE_DEBUG;
        hr = D3D11CreateDevice(Adapter.Get(),
            Adapter ? D3D_DRIVER_TYPE_UNKNOWN : D3D_DRIVER_TYPE_HARDWARE,
            nullptr, Flags, Levels, _countof(Levels), D3D11_SDK_VERSION,
            Device.GetAddressOf(), &FeatureLevel, Context.GetAddressOf());
    }

    if (FAILED(hr))
    {
        MessageBoxW(nullptr, L"D3D11 디바이스 생성 실패", L"JEngine", MB_OK | MB_ICONERROR);
        return;
    }



}

void FD3D11DynamicRHI::Shutdown()
{
    if (Context)
    {
        Context->ClearState();   // 바인딩된 리소스 참조를 모두 풂
        Context->Flush();        // 남은 명령을 GPU로 보냄
    }
    Context.Reset();
    Device.Reset();
    Adapter.Reset();
    DXGIFactory.Reset();
}

void FD3D11DynamicRHI::RHIBeginDrawingViewport(FRHIViewport* InViewport)
{
    FD3D11Viewport* Viewport = static_cast<FD3D11Viewport*>(InViewport);

    ID3D11RenderTargetView* RTV = Viewport->GetBackBufferRTV();
    Context->OMSetRenderTargets(1, &RTV, nullptr);

    D3D11_VIEWPORT VP = {};
    VP.Width = (float)Viewport->GetSizeX();
    VP.Height = (float)Viewport->GetSizeY();
    VP.MaxDepth = 1.0f;
    Context->RSSetViewports(1, &VP);

}

void FD3D11DynamicRHI::RHIEndDrawingViewport(FRHIViewport* InViewport)
{
    FD3D11Viewport* Viewport = static_cast<FD3D11Viewport*>(InViewport);

    Viewport->Present(true);
}

void FD3D11DynamicRHI::RHIClearViewport(FRHIViewport* InViewport, const float Color[4])
{
    FD3D11Viewport* Viewport = static_cast<FD3D11Viewport*>(InViewport);
    Context->ClearRenderTargetView(Viewport->GetBackBufferRTV(), Color);
}

FRHIViewport* FD3D11DynamicRHI::RHICreateViewport(void* WindowHandle, uint32_t SizeX, uint32_t SizeY)
{
    return new FD3D11Viewport(this, static_cast<HWND>(WindowHandle), SizeX, SizeY);
}

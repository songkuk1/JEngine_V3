#include "D3D11DynamicRHI.h"
#include "D3D11Viewport.h"
#include "D3D11Buffer.h"
#include "D3D11VertexShader.h"
#include "D3D11PixelShader.h"
#include "D3D11VertexDeclaration.h"
#include "D3D11GraphicsPipelineState.h"

static UINT ToD3D11BindFlags(EBufferUsage Usage)
{
    switch (Usage)
    {
    case EBufferUsage::Vertex: return D3D11_BIND_VERTEX_BUFFER;
    case EBufferUsage::Index:  return D3D11_BIND_INDEX_BUFFER;
    }
    return 0;
}

static DXGI_FORMAT ToDXGIFormat(EVertexElementType Type)
{
    switch (Type)
    {
    case EVertexElementType::Float2: return DXGI_FORMAT_R32G32_FLOAT;
    case EVertexElementType::Float3: return DXGI_FORMAT_R32G32B32_FLOAT;
    case EVertexElementType::Float4: return DXGI_FORMAT_R32G32B32A32_FLOAT;
    }
    return DXGI_FORMAT_UNKNOWN;
}

static D3D11_PRIMITIVE_TOPOLOGY ToD3D11Topology(EPrimitiveType Type)
{
    switch (Type)
    {
    case EPrimitiveType::TriangleList: return D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
    case EPrimitiveType::LineList:     return D3D11_PRIMITIVE_TOPOLOGY_LINELIST;
    }
    return D3D11_PRIMITIVE_TOPOLOGY_UNDEFINED;
}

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

FRHIBuffer* FD3D11DynamicRHI::RHICreateBuffer(const void* Data, uint32_t Size, uint32_t Stride, EBufferUsage Usage)
{
    D3D11_BUFFER_DESC Desc = {};
    Desc.ByteWidth = Size;                      // 전체 바이트 수
    Desc.Usage = D3D11_USAGE_IMMUTABLE;      // 만든 뒤 바꾸지 않음
    Desc.BindFlags = ToD3D11BindFlags(Usage);

    D3D11_SUBRESOURCE_DATA InitData = {};
    InitData.pSysMem = Data;

    ComPtr<ID3D11Buffer> Buffer;
    if (FAILED(Device->CreateBuffer(&Desc, &InitData, Buffer.GetAddressOf())))
    {
        return nullptr;
    }

    return new FD3D11Buffer(Buffer, Size, Stride, Usage);
}

FRHIVertexShader* FD3D11DynamicRHI::RHICreateVertexShader(const void* Code, size_t Size)
{
    ComPtr<ID3D11VertexShader> Resource;
    if (FAILED(Device->CreateVertexShader(Code, Size, nullptr, Resource.GetAddressOf())))
    {
        return nullptr;
    }

    FD3D11VertexShader* Shader = new FD3D11VertexShader();
    Shader->Resource = Resource;

    const uint8* Bytes = static_cast<const uint8*>(Code);
    Shader->Code.assign(Bytes, Bytes + Size);

    return Shader;
}

FRHIPixelShader* FD3D11DynamicRHI::RHICreatePixelShader(const void* Code, size_t Size)
{
    ComPtr<ID3D11PixelShader> Resource;

    if (FAILED(Device->CreatePixelShader(Code, Size, nullptr, Resource.GetAddressOf())))
    {
        return nullptr;
    }

    FD3D11PixelShader* Shader = new FD3D11PixelShader();
    Shader->Resource = Resource;

    return Shader;
}

FRHIVertexDeclaration* FD3D11DynamicRHI::RHICreateVertexDeclaration(const TArray<FVertexElement>& Elements)
{
    FD3D11VertexDeclaration* Declaration = new FD3D11VertexDeclaration();

    for (const FVertexElement& Element : Elements)
    {
        D3D11_INPUT_ELEMENT_DESC Desc = {};
        Desc.SemanticName = Element.SemanticName;
        Desc.Format = ToDXGIFormat(Element.Type);
        Desc.AlignedByteOffset = Element.Offset;
        Desc.InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        Declaration->Elements.push_back(Desc);
    }

    return Declaration;
}

FRHIGraphicsPipelineState* FD3D11DynamicRHI::RHICreateGraphicsPipelineState(const FGraphicsPipelineStateInitializer& Initializer)
{
    if (!Initializer.VertexDeclaration || !Initializer.VertexShader || !Initializer.PixelShader)
    {
        return nullptr;
    }

    const FD3D11VertexDeclaration* Declaration = static_cast<const FD3D11VertexDeclaration*>(Initializer.VertexDeclaration);
    const FD3D11VertexShader* VertexShader = static_cast<const FD3D11VertexShader*>(Initializer.VertexShader);
    const FD3D11PixelShader* PixelShader = static_cast<const FD3D11PixelShader*>(Initializer.PixelShader);

    // 정점 구성이 버텍스 셰이더의 입력과 맞는지 바이트코드로 검사한다
    ComPtr<ID3D11InputLayout> InputLayout;
    if (FAILED(Device->CreateInputLayout(
        Declaration->Elements.data(), static_cast<UINT>(Declaration->Elements.size()),
        VertexShader->Code.data(), VertexShader->Code.size(),
        InputLayout.GetAddressOf())))
    {
        return nullptr;
    }

    FD3D11GraphicsPipelineState* PipelineState = new FD3D11GraphicsPipelineState();
    PipelineState->InputLayout = InputLayout;
    PipelineState->VertexShader = VertexShader->Resource;
    PipelineState->PixelShader = PixelShader->Resource;
    PipelineState->PrimitiveTopology = ToD3D11Topology(Initializer.PrimitiveType);
    return PipelineState;
}

void FD3D11DynamicRHI::RHISetGraphicsPipelineState(FRHIGraphicsPipelineState* InPipelineState)
{
    FD3D11GraphicsPipelineState* PSO = static_cast<FD3D11GraphicsPipelineState*>(InPipelineState);

    Context->IASetInputLayout(PSO->InputLayout.Get());
    Context->IASetPrimitiveTopology(PSO->PrimitiveTopology);
    Context->VSSetShader(PSO->VertexShader.Get(), nullptr, 0);
    Context->PSSetShader(PSO->PixelShader.Get(), nullptr, 0);

    PrimitiveTopology = PSO->PrimitiveTopology;
}

void FD3D11DynamicRHI::RHISetStreamSource(uint32_t Slot, FRHIBuffer* InVertexBuffer)
{
    FD3D11Buffer* VertexBuffer = static_cast<FD3D11Buffer*>(InVertexBuffer);

    ID3D11Buffer* Buffer = VertexBuffer->GetBuffer();
    UINT Stride = VertexBuffer->GetStride();
    UINT Offset = 0;
    Context->IASetVertexBuffers(Slot, 1, &Buffer, &Stride, &Offset);
}

void FD3D11DynamicRHI::RHIDrawPrimitive(uint32_t FirstVertex, uint32_t NumPrimitives)
{
    // D3D11의 Draw는 도형 수가 아니라 정점 수를 받는다
    const UINT VerticesPerPrimitive = (PrimitiveTopology == D3D11_PRIMITIVE_TOPOLOGY_LINELIST) ? 2 : 3;
    Context->Draw(NumPrimitives * VerticesPerPrimitive, FirstVertex);
}

FRHIViewport* FD3D11DynamicRHI::RHICreateViewport(void* WindowHandle, uint32_t SizeX, uint32_t SizeY)
{
    return new FD3D11Viewport(this, static_cast<HWND>(WindowHandle), SizeX, SizeY);
}

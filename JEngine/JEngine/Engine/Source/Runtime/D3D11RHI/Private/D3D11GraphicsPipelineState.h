#pragma once
#include "RHIResources.h"
#include <wrl/client.h>
#include <d3d11.h>

using Microsoft::WRL::ComPtr;

// D3D11에는 PSO가 없으므로, 그릴 때 한꺼번에 설정할 상태를 묶어 둔다
class FD3D11GraphicsPipelineState : public FRHIGraphicsPipelineState
{
public:
	// ComPtr이 참조 횟수를 늘리므로 FRHIVertexShader 등을 먼저 지워도 안전하다
	ComPtr<ID3D11InputLayout>  InputLayout;
	ComPtr<ID3D11VertexShader> VertexShader;
	ComPtr<ID3D11PixelShader>  PixelShader;
	D3D11_PRIMITIVE_TOPOLOGY   PrimitiveTopology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
};

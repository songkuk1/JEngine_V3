#pragma once
#include "RHIResources.h"
#include <wrl/client.h>
#include <d3d11.h>
#include <dxgi.h>
#include <d3dcompiler.h>

using Microsoft::WRL::ComPtr;

class FD3D11PixelShader : public FRHIPixelShader
{
public:
	ComPtr<ID3D11PixelShader> Resource;

};
#pragma once
#include "RHIResources.h"
#include <wrl/client.h>
#include <d3d11.h>
#include <dxgi.h>
#include <d3dcompiler.h>
#include "Containers/Array.h"


using Microsoft::WRL::ComPtr;

class FD3D11VertexShader : public FRHIVertexShader
{
public:
	ComPtr<ID3D11VertexShader> Resource;
	TArray<uint8> Code;


};
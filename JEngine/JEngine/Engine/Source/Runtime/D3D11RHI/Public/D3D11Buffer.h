#pragma once
#include "RHIResources.h"
#include <wrl/client.h>
#include <d3d11.h>
#include <dxgi.h>
#include <d3dcompiler.h>

using Microsoft::WRL::ComPtr;


class FD3D11Buffer : public FRHIBuffer
{
public:
	FD3D11Buffer(ComPtr<ID3D11Buffer> InBuffer, uint32_t InSize, uint32_t InStride, EBufferUsage InUsage) : FRHIBuffer(InSize, InStride, InUsage), Buffer(InBuffer)
	{ }

	ID3D11Buffer* GetBuffer() const { return Buffer.Get(); }

private:
	ComPtr<ID3D11Buffer> Buffer;
};
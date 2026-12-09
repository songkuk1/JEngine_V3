#pragma once
#include "DynamicRHI.h"
#include <wrl/client.h>
#include <d3d11.h>
#include <d3dcompiler.h>

using Microsoft::WRL::ComPtr;

class FD3D11DynamicRHI : public FDynamicRHI
{
public:
	~FD3D11DynamicRHI();
	void Init() override;
	void RHIExit() override;
private:
	ComPtr<ID3D11Device> Device;
	ComPtr<ID3D11DeviceContext> Context;


};
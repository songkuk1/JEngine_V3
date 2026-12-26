#pragma once
#include "RHIResources.h"
#include "Containers/Array.h"
#include <d3d11.h>

class FD3D11VertexDeclaration : public FRHIVertexDeclaration
{
public:
	// 입력 레이아웃은 버텍스 셰이더도 있어야 만들 수 있어서, 여기서는 설명만 보관한다
	TArray<D3D11_INPUT_ELEMENT_DESC> Elements;
};

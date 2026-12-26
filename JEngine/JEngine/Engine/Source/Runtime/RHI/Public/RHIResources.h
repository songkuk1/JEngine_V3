#pragma once
#include "CoreTypes.h"
#include "RHIDefinitions.h"
#include <cstdint>

class RHI_API FRHIViewport
{
public:
	virtual ~FRHIViewport() {}
	virtual void Resize(uint32_t Width, uint32_t Height) = 0;
	virtual void Present(bool bVSync) = 0;
	virtual uint32_t GetSizeX() const = 0;
	virtual uint32_t GetSizeY() const = 0;

};

//버퍼
class RHI_API FRHIBuffer
{
public:
    FRHIBuffer(uint32_t InSize, uint32_t InStride, EBufferUsage InUsage)
        : Size(InSize), Stride(InStride), Usage(InUsage) 
    {}
    virtual ~FRHIBuffer() {}

    uint32_t GetSize() const { return Size; }
    uint32_t GetStride() const { return Stride; }
    EBufferUsage GetUsage() const { return Usage; }

private:
    uint32_t Size = 0;       // 전체 바이트 수
    uint32_t Stride = 0;     // 정점(인덱스) 하나의 바이트 수
    EBufferUsage Usage = EBufferUsage::Vertex;

};

//상수 버퍼
struct RHI_API FRHIUniformBuffer
{


};


class RHI_API FRHIShader
{
public:
    virtual ~FRHIShader() {}
};

class RHI_API FRHIVertexShader : public FRHIShader {};
class RHI_API FRHIPixelShader : public FRHIShader {};

// 정점 안에 들어 있는 요소 하나 (UE FVertexElement)
struct FVertexElement
{
	const char* SemanticName = nullptr;   // HLSL 입력의 시맨틱과 같아야 한다. 문자열 리터럴만 넣는다
	uint32_t Offset = 0;                  // 정점 시작에서 몇 바이트 뒤에 있는지
	EVertexElementType Type = EVertexElementType::Float3;
};

// 정점 구성: 정점 하나가 어떤 요소들로 이루어졌는지
class RHI_API FRHIVertexDeclaration
{
public:
	virtual ~FRHIVertexDeclaration() {}
};

// PSO를 만들 때 넘기는 값. 가리키기만 하고 소유하지 않는다 (UE FGraphicsPipelineStateInitializer)
struct FGraphicsPipelineStateInitializer
{
	FRHIVertexDeclaration* VertexDeclaration = nullptr;
	FRHIVertexShader* VertexShader = nullptr;
	FRHIPixelShader* PixelShader = nullptr;
	EPrimitiveType PrimitiveType = EPrimitiveType::TriangleList;
};

// PSO: 정점 구성과 셰이더를 묶은 그리기 상태. 셰이더 조합마다 하나씩 만든다
class RHI_API FRHIGraphicsPipelineState
{
public:
	virtual ~FRHIGraphicsPipelineState() {}
};

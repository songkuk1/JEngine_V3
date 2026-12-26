#pragma once
#include <cstdint>

// RHI 전체가 함께 쓰는 enum 모음 (UE RHIDefinitions.h)

// 버퍼의 용도. D3D11_BIND_* 값으로 바꾸는 일은 D3D11RHI가 한다
enum class EBufferUsage : uint8_t
{
	Vertex,
	Index,
};

// 정점 요소 하나의 형식 (UE EVertexElementType)
enum class EVertexElementType : uint8_t
{
	Float2,
	Float3,
	Float4,
};

// 정점을 어떤 도형으로 묶을지 (UE EPrimitiveType)
enum class EPrimitiveType : uint8_t
{
	TriangleList,
	LineList,
};

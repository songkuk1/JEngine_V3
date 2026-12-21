#pragma once


// 행 우선(row-major), 행 벡터 규약: v' = v * M (UE와 같다)
// alignas(16): 각 행(float 4개 = 16바이트)을 SSE 레지스터로 한 번에 읽고 쓰기(_mm_load_ps) 위해 필요하다
struct CORE_API alignas(16) FMatrix
{
public:

	FMatrix();

	float m[4][4] =
	{
		{ 1.0f,0.0f,0.0f,0.0f },
		{ 0.0f,1.0f,0.0f,0.0f },
		{ 0.0f,0.0f,1.0f,0.0f },
		{ 0.0f,0.0f,0.0f,1.0f }
	};

	FMatrix& Transpose();

	// 행렬 곱 (UE FMatrix::operator*, 내부는 VectorMatrixMultiply)
	FMatrix operator*(const FMatrix& Other) const;
	FMatrix& operator*=(const FMatrix& Other);

	// 성분별 덧셈 (UE FMatrix::operator+)
	FMatrix operator+(const FMatrix& Other) const;
	FMatrix& operator+=(const FMatrix& Other);

	// 스칼라 곱 (UE FMatrix::operator*(float))
	FMatrix operator*(float Scale) const;
	FMatrix& operator*=(float Scale);

	// 정확히 같은지 비교한다 (오차 허용 비교는 UE의 Equals(Other, Tolerance))
	bool operator==(const FMatrix& Other) const;
	bool operator!=(const FMatrix& Other) const;
};


// 헤더의 자유 함수는 inline이 없으면 include한 cpp마다 정의가 생겨 LNK2005가 난다
inline FMatrix GetIdentity()
{
	return FMatrix();
}
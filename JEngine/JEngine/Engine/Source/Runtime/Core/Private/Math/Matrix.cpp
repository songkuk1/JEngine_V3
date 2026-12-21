#include "Math/Matrix.h"
#include <xmmintrin.h>   // SSE (__m128, _mm_*_ps). x64는 SSE2를 항상 지원한다

// 단위 행렬은 멤버 기본값(m의 초기화 식)이 채운다
FMatrix::FMatrix()
{
}

// 결과의 i행 = A의 i행 성분 4개로 B의 4개 행을 섞은 것
//   C[i] = A[i][0]*B[0] + A[i][1]*B[1] + A[i][2]*B[2] + A[i][3]*B[3]
// 스칼라로는 곱 64번 + 덧셈 48번, SSE로는 행마다 곱 4번 + 덧셈 3번(각 4개 동시)이다
FMatrix FMatrix::operator*(const FMatrix& Other) const
{
	const __m128 B0 = _mm_load_ps(Other.m[0]);
	const __m128 B1 = _mm_load_ps(Other.m[1]);
	const __m128 B2 = _mm_load_ps(Other.m[2]);
	const __m128 B3 = _mm_load_ps(Other.m[3]);

	FMatrix Result;
	for (int i = 0; i < 4; ++i)
	{
		// _mm_set1_ps: 스칼라 하나를 레지스터 4칸에 복제한다
		__m128 Row = _mm_mul_ps(_mm_set1_ps(m[i][0]), B0);
		Row = _mm_add_ps(Row, _mm_mul_ps(_mm_set1_ps(m[i][1]), B1));
		Row = _mm_add_ps(Row, _mm_mul_ps(_mm_set1_ps(m[i][2]), B2));
		Row = _mm_add_ps(Row, _mm_mul_ps(_mm_set1_ps(m[i][3]), B3));
		_mm_store_ps(Result.m[i], Row);
	}
	return Result;
}

FMatrix& FMatrix::operator*=(const FMatrix& Other)
{
	// 결과를 임시에 다 계산한 뒤 덮어쓴다.
	// 제자리에서 행을 쓰면 아래 행 계산(A *= A일 때 Other도 this)이 이미 바뀐 값을 읽는다.
	*this = *this * Other;
	return *this;
}

FMatrix FMatrix::operator+(const FMatrix& Other) const
{
	FMatrix Result = *this;
	Result += Other;
	return Result;
}

FMatrix& FMatrix::operator+=(const FMatrix& Other)
{
	for (int i = 0; i < 4; ++i)
	{
		_mm_store_ps(m[i], _mm_add_ps(_mm_load_ps(m[i]), _mm_load_ps(Other.m[i])));
	}
	return *this;
}

FMatrix FMatrix::operator*(float Scale) const
{
	FMatrix Result = *this;
	Result *= Scale;
	return Result;
}

FMatrix& FMatrix::operator*=(float Scale)
{
	const __m128 S = _mm_set1_ps(Scale);
	for (int i = 0; i < 4; ++i)
	{
		_mm_store_ps(m[i], _mm_mul_ps(_mm_load_ps(m[i]), S));
	}
	return *this;
}

bool FMatrix::operator==(const FMatrix& Other) const
{
	for (int i = 0; i < 4; ++i)
	{
		// 같은 칸은 비트 1111, 다른 칸은 0000. movemask로 4칸의 부호 비트를 모아 0xF면 행 전체가 같다
		const __m128 Eq = _mm_cmpeq_ps(_mm_load_ps(m[i]), _mm_load_ps(Other.m[i]));
		if (_mm_movemask_ps(Eq) != 0xF)
		{
			return false;
		}
	}
	return true;
}

bool FMatrix::operator!=(const FMatrix& Other) const
{
	return !(*this == Other);
}

FMatrix& FMatrix::Transpose()
{
	__m128 Row0 = _mm_load_ps(m[0]);
	__m128 Row1 = _mm_load_ps(m[1]);
	__m128 Row2 = _mm_load_ps(m[2]);
	__m128 Row3 = _mm_load_ps(m[3]);

	// 레지스터 4개를 섞어(unpack/shuffle) 행과 열을 맞바꾼다. 결과가 다시 Row0~3에 들어간다
	_MM_TRANSPOSE4_PS(Row0, Row1, Row2, Row3);

	_mm_store_ps(m[0], Row0);
	_mm_store_ps(m[1], Row1);
	_mm_store_ps(m[2], Row2);
	_mm_store_ps(m[3], Row3);
	return *this;
}

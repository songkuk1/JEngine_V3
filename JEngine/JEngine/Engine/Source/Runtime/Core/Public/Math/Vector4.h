#pragma once
#include <xmmintrin.h>   // SSE (__m128, _mm_*_ps)


// float 4개 = 16바이트 = SSE 레지스터 하나. x, y, z, a가 이 순서로 붙어 있어야 &x 하나로 4개를 한 번에 읽는다.
// alignas(16): _mm_load_ps는 16바이트 경계 주소만 읽는다. 정렬이 어긋나면 실행 중 접근 위반으로 죽는다.
// 연산자가 작고 자주 불리므로 UE의 FVector4처럼 헤더에 inline으로 둔다 (그래서 CORE_API가 필요 없다)
struct alignas(16) FVector4
{
	float x;
	float y;
	float z;
	float a;

	FVector4() : x(0.0f), y(0.0f), z(0.0f), a(0.0f) {}
	FVector4(float InX, float InY, float InZ, float InA) : x(InX), y(InY), z(InZ), a(InA) {}

	// 이항 연산자: 원본은 그대로 두고 새 값을 돌려준다
	FVector4 operator+(const FVector4& Other) const { return FromRegister(_mm_add_ps(Load(), Other.Load())); }
	FVector4 operator-(const FVector4& Other) const { return FromRegister(_mm_sub_ps(Load(), Other.Load())); }
	FVector4 operator*(const FVector4& Other) const { return FromRegister(_mm_mul_ps(Load(), Other.Load())); } // 성분별 곱
	FVector4 operator/(const FVector4& Other) const { return FromRegister(_mm_div_ps(Load(), Other.Load())); } // 성분별 나눗셈
	FVector4 operator*(float Scale) const { return FromRegister(_mm_mul_ps(Load(), _mm_set1_ps(Scale))); }
	FVector4 operator/(float Scale) const { return FromRegister(_mm_div_ps(Load(), _mm_set1_ps(Scale))); }

	// 부호 반전: 부호 비트만 XOR로 뒤집는다 (-0.0f는 부호 비트만 1인 값)
	FVector4 operator-() const { return FromRegister(_mm_xor_ps(Load(), _mm_set1_ps(-0.0f))); }

	// 복합 대입: 자기 자신을 바꾸고 *this를 돌려준다
	FVector4& operator+=(const FVector4& Other) { Store(_mm_add_ps(Load(), Other.Load())); return *this; }
	FVector4& operator-=(const FVector4& Other) { Store(_mm_sub_ps(Load(), Other.Load())); return *this; }
	FVector4& operator*=(const FVector4& Other) { Store(_mm_mul_ps(Load(), Other.Load())); return *this; }
	FVector4& operator/=(const FVector4& Other) { Store(_mm_div_ps(Load(), Other.Load())); return *this; }
	FVector4& operator*=(float Scale) { Store(_mm_mul_ps(Load(), _mm_set1_ps(Scale))); return *this; }
	FVector4& operator/=(float Scale) { Store(_mm_div_ps(Load(), _mm_set1_ps(Scale))); return *this; }

	// 정확히 같은지 비교한다. 4칸 비교 결과의 부호 비트를 모아 0xF면 전부 같다
	bool operator==(const FVector4& Other) const { return _mm_movemask_ps(_mm_cmpeq_ps(Load(), Other.Load())) == 0xF; }
	bool operator!=(const FVector4& Other) const { return !(*this == Other); }

	float& operator[](int Index) { return (&x)[Index]; }
	float operator[](int Index) const { return (&x)[Index]; }

private:
	__m128 Load() const { return _mm_load_ps(&x); }
	void Store(__m128 Value) { _mm_store_ps(&x, Value); }
	static FVector4 FromRegister(__m128 Value)
	{
		FVector4 Result;
		Result.Store(Value);
		return Result;
	}
};

// 2.0f * V 처럼 왼쪽이 float인 경우는 멤버로 만들 수 없어 밖에 둔다 (헤더라 inline 필요)
inline FVector4 operator*(float Scale, const FVector4& V)
{
	return V * Scale;
}

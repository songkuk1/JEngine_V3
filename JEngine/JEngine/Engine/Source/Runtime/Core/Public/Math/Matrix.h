#pragma once
#include "Vector.h"
#include "Rotator.h"
#include <cmath>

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

inline FMatrix MakeViewMatrix(const FVector& C,const FRotator& Rot)
{
	FMatrix V;

	const float ToRad = 3.14159265f / 180.0f;

	const float SP = std::sin(Rot.Pitch * ToRad), CP = std::cos(Rot.Pitch * ToRad);
	const float SY = std::sin(Rot.Yaw * ToRad), CY = std::cos(Rot.Yaw * ToRad);
	const float SR = std::sin(Rot.Roll * ToRad), CR = std::cos(Rot.Roll * ToRad);

	const FVector F{ CP * CY, CP * SY, SP };
	const FVector R{ SR * SP * CY - CR * SY, SR * SP * SY + CR * CY, -SR * CP };
	const FVector U{ -(CR * SP * CY + SR * SY), CY * SR - CR * SP * SY, CR * CP };

	V.m[0][0] = R.x;  V.m[0][1] = U.x;  V.m[0][2] = F.x;
	V.m[1][0] = R.y;  V.m[1][1] = U.y;  V.m[1][2] = F.y;
	V.m[2][0] = R.z;  V.m[2][1] = U.z;  V.m[2][2] = F.z;
	V.m[3][0] = -(C.x * R.x + C.y * R.y + C.z * R.z);
	V.m[3][1] = -(C.x * U.x + C.y * U.y + C.z * U.z);
	V.m[3][2] = -(C.x * F.x + C.y * F.y + C.z * F.z);



	return V;
}

inline FMatrix MakePerspectiveMatrix(float FovXDegrees, float Aspect, float Near, float Far)
{
	const float HalfFov = FovXDegrees * 0.5f * 3.14159265f / 180.0f;
	const float XS = 1.0f / std::tan(HalfFov);
	const float YS = XS * Aspect;          // Aspect = 가로 / 세로

	FMatrix P;                             // 단위 행렬로 시작한다
	P.m[0][0] = XS;
	P.m[1][1] = YS;
	P.m[2][2] = Far / (Far - Near);
	P.m[2][3] = 1.0f;                      // 깊이를 w로 옮긴다
	P.m[3][2] = -Near * Far / (Far - Near);
	P.m[3][3] = 0.0f;                      // 단위 행렬의 1을 지운다
	return P;
}
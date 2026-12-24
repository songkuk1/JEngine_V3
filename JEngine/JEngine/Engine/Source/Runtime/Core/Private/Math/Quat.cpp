#include "Math/Quat.h"

FMatrix FQuat::ToMatrix()
{
    FMatrix result;

    // 행 벡터 규약(v' = v * M). 단위 쿼터니언일 때만 맞다
    const float XX = X * X;
    const float YY = Y * Y;
    const float ZZ = Z * Z;
    const float XY = X * Y;
    const float XZ = X * Z;
    const float YZ = Y * Z;
    const float XW = X * W;
    const float YW = Y * W;
    const float ZW = Z * W;

    result.m[0][0] = 1.0f - 2.0f * (YY + ZZ);
    result.m[0][1] = 2.0f * (XY + ZW);
    result.m[0][2] = 2.0f * (XZ - YW);

    result.m[1][0] = 2.0f * (XY - ZW);
    result.m[1][1] = 1.0f - 2.0f * (XX + ZZ);
    result.m[1][2] = 2.0f * (YZ + XW);

    result.m[2][0] = 2.0f * (XZ + YW);
    result.m[2][1] = 2.0f * (YZ - XW);
    result.m[2][2] = 1.0f - 2.0f * (XX + YY);

    // 4행과 4열은 FMatrix 기본값(단위 행렬)을 그대로 쓴다
    return result;
}

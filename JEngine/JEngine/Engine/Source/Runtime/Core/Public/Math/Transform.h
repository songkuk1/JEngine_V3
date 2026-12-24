#pragma once
#include "Math/Vector.h"
#include "Math/Quat.h"

struct FTransform
{
	FVector Translation;
	FVector Scale3D;
	FQuat Rotation;
};
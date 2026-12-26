#pragma once
#include "Math/Matrix.h"

struct FSceneView
{
    FMatrix ViewMatrix;
    FMatrix ProjectionMatrix;
    FMatrix ViewProjectionMatrix;
};
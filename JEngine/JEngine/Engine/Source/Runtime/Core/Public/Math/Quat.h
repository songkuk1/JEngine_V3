#pragma once
#include "Matrix.h"


struct FQuat
{
	float X = 0.0f;
	float Y = 0.0f;
	float Z = 0.0f;
	float W = 1.0f;
	
	FMatrix ToMatrix();

};
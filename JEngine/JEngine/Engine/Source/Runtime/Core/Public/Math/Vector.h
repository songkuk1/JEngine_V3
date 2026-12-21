#pragma once


struct FVector
{
	float x;
	float y;
	float z;

	FVector operator-(const FVector& Other)
	{
		return FVector(x - Other.x, y - Other.y, z - Other.z);
	}

	FVector operator+(const FVector& Other)
	{
		return FVector(x + Other.x, y + Other.y, z + Other.z);
	}

	FVector& operator-=(const FVector& Other)
	{
		x -= Other.x;     
		y -= Other.y;
		z -= Other.z;
		return *this;     
	}

	FVector& operator+=(const FVector& Other)
	{
		x += Other.x;
		y += Other.y;
		z += Other.z;
		return *this;      
	}
};
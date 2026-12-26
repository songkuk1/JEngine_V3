#pragma once


struct FRotator
{
	FRotator() = default;

	FRotator(float InPitch, float InYaw, float InRoll) : Pitch(InPitch), Yaw(InYaw), Roll(InRoll)
	{};

	float Pitch = 0.0f;
	float Yaw = 0.0f;
	float Roll = 0.0f;

};
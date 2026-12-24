#pragma once


struct FRotator
{
	FRotator(float InPitch, float InYaw, float InRoll) : Pitch(InPitch), Yaw(InYaw), Roll(InRoll)
	{};

	float Pitch;   
	float Yaw;     
	float Roll;   

};
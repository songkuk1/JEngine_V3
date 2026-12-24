#pragma once
#include "Components/ActorComponent.h"
#include "Math/Vector.h"
#include "Math/Rotator.h"
#include "Math/Transform.h"


class USceneComponent : public UActorComponent
{
	//부모기준 이동,회전,스케일
	FVector RelativeTranslation;
	FVector RelativeScale;
	FRotator RelativeRotation;

	FTransform ComponentToWorld;

};
#pragma once
#include "Components/SceneComponent.h"
#include "Engine/PrimitiveSceneProxy.h"

class UWorld;

class UPrimitiveComponent : public USceneComponent
{
public:
	FPrimitiveSceneProxy* SceneProxy;
	FPrimitiveSceneProxy* CreateSceneProxy();
private:
	void RegisterComponentWithWorld(UWorld* InWorld);

};
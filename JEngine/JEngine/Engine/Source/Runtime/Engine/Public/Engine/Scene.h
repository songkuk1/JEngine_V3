#pragma once
#include "PrimitiveSceneProxy.h"
#include "Containers/Array.h"
#include "SceneInterface.h"

class UPrimitiveComponent;

class FScene : public FSceneInterface
{
	TArray<FPrimitiveSceneProxy*> Primitives;
public:
	void AddPrimitive(UPrimitiveComponent* Component) override;
	void RemovePrimitive(UPrimitiveComponent* Component) override;


};
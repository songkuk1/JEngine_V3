#pragma once
#include "PrimitiveSceneProxy.h"
#include "Containers/Array.h"

class UPrimitiveComponent;

class FScene
{
	TArray<FPrimitiveSceneProxy*> Primitives;
public:
	void AddPrimitive(UPrimitiveComponent* Component);
	void RemovePrimitive(UPrimitiveComponent* Component);



};
#pragma once
#include "Engine/EngineTypes.h"

class FSceneInterface;

class ENGINE_API UWorld
{
public:
	~UWorld();
	void Tick();

	static UWorld* CreateWorld(const EWorldType InWorldType);

	EWorldType GetWorldType() const { return WorldType; }

	FSceneInterface* Scene = nullptr;

private:
	EWorldType WorldType = EWorldType::None;

};

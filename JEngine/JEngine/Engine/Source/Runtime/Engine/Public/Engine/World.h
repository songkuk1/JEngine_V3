#pragma once
#include "Engine/EngineTypes.h"

class ENGINE_API UWorld
{
public:
	void Tick();

	static UWorld* CreateWorld(const EWorldType InWorldType);

	EWorldType GetWorldType() const { return WorldType; }

private:
	EWorldType WorldType = EWorldType::None;

};

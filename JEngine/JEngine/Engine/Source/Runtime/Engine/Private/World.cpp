#include "Engine/World.h"

UWorld* UWorld::CreateWorld(const EWorldType InWorldType)
{
	UWorld* NewWorld = new UWorld();    
	NewWorld->WorldType = InWorldType;
	return NewWorld;
}

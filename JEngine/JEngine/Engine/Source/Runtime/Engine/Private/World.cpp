#include "Engine/World.h"
#include "Engine/SceneInterface.h"

UWorld::~UWorld()
{
	delete Scene;
}

UWorld* UWorld::CreateWorld(const EWorldType InWorldType)
{
	UWorld* NewWorld = new UWorld();    
	NewWorld->Scene = AllocateScene();
	NewWorld->WorldType = InWorldType;
	return NewWorld;
}

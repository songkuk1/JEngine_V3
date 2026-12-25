#include "ActorComponent.h"
#include "Engine/World.h"


void UActorComponent::RegisterComponentWithWorld(UWorld* InWorld)
{
	if (!InWorld || bRegistered)
		return;

		World = InWorld;

		bRegistered = true;




	CreateRenderState();
}

#include "PrimitiveComponent.h"
#include "Engine/World.h"
#include "Engine/SceneInterface.h"


void UPrimitiveComponent::CreateRenderState()
{
	GetWorld()->Scene->AddPrimitive(this);

}

void UPrimitiveComponent::DestroyRenderState()
{
	GetWorld()->Scene->RemovePrimitive(this);
}

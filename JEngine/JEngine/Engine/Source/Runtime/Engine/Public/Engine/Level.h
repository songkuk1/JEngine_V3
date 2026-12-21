#pragma once
#include "Containers/Array.h"

class AActor;
class UWorld;

class ENGINE_API ULevel
{
	TArray<AActor*> Actors;  
	UWorld* OwningWorld;
};
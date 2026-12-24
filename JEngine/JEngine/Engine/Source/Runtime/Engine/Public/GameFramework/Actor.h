#pragma once
#include "Containers/Array.h"


class UWorld;
class UActorComponent;

class ENGINE_API AActor
{

	void Tick();

	TArray<UActorComponent*> OwnedComponents;
	
	//액터 스폰시 자신의 모든 컴포넌트를 등록시킨다.
	void RegisterAllComponents(UWorld* InWorld);


};
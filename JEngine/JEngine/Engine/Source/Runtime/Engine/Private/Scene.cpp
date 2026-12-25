#include "Engine/Scene.h"
#include "Components/PrimitiveComponent.h"

void FScene::AddPrimitive(UPrimitiveComponent* Component)
{
	FPrimitiveSceneProxy* Proxy = Component->CreateSceneProxy();
	Component->SceneProxy = Proxy;
	Proxy->PackedIndex = (int)Primitives.size();
	Primitives.push_back(Proxy);
}

void FScene::RemovePrimitive(UPrimitiveComponent* Component)
{
	FPrimitiveSceneProxy* Proxy = Component->SceneProxy;
	if (!Proxy) return;
	int Index = Proxy->PackedIndex;
	Primitives[Index] = Primitives.back();

	Primitives[Index]->PackedIndex = Index;
	Primitives.pop_back();

	Component->SceneProxy = nullptr;
	delete Proxy;

}

FSceneInterface* AllocateScene()
{
	return new FScene();
}
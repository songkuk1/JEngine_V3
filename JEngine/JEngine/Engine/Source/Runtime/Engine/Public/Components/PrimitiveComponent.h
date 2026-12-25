#pragma once
#include "Components/SceneComponent.h"
#include "Engine/PrimitiveSceneProxy.h"

class UWorld;

class UPrimitiveComponent : public USceneComponent
{
public:
	FPrimitiveSceneProxy* SceneProxy;
	FPrimitiveSceneProxy* CreateSceneProxy();

	//렌더링 데이터 만들기를 시작하는 함수
	virtual void CreateRenderState() override;
	virtual void DestroyRenderState() override;
private:

};
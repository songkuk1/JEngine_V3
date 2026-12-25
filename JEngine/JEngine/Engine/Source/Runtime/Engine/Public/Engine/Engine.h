#pragma once
#include "Engine/EngineTypes.h"
#include "Engine/WorldContext.h"       
#include "Containers/Containers.h"
#include "RHIResources.h"

class ENGINE_API UEngine
{
public:
	// GEngine(UEngine*)로 delete할 때 파생 클래스 소멸자까지 불리게 한다
	virtual ~UEngine();

	virtual void Init() = 0;
	virtual void Tick(float deltaTime) = 0;
	virtual void DrawViewports() = 0;

	FWorldContext& CreateNewWorldContext(EWorldType World);
protected:
	TArray<FWorldContext*> WorldContexts;
	FRHIViewport* Viewport = nullptr;
};

// 정의는 Private/Engine.cpp 한 곳에만 둔다
extern ENGINE_API UEngine* GEngine;
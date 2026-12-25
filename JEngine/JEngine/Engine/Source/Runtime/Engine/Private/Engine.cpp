#include "Engine/Engine.h"
#include "Engine/World.h"   // delete Context->World에 UWorld 정의가 필요하다

// 프로그램 전체에 하나뿐인 엔진 객체. FEngineLoop::Init에서 값을 넣는다.
UEngine* GEngine = nullptr;


UEngine::~UEngine()
{
	for (FWorldContext* Context : WorldContexts)
	{
		delete Context->World;
		delete Context;
	}

	delete Viewport;
}

FWorldContext& UEngine::CreateNewWorldContext(EWorldType WorldType)
{
	FWorldContext* NewWorldContext = new FWorldContext;

	WorldContexts.push_back(NewWorldContext);
	NewWorldContext->WorldType = WorldType;
	return *NewWorldContext;

}
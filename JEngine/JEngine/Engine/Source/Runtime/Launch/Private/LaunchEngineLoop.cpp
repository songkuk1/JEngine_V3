#include "LaunchEngineLoop.h"
#include "Engine/Engine.h"

void FEngineLoop::Init(UEngine* InEngine)
{
	GEngine = InEngine;
	GEngine->Init();
}

void FEngineLoop::mainLoop()
{
	GEngine->Tick();

}

void FEngineLoop::Exit()
{
	delete GEngine;
	GEngine = nullptr;
}

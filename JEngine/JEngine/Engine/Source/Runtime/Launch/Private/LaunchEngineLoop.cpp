#include "LaunchEngineLoop.h"
#include "Engine/Engine.h"
#include "DynamicRHI.h"  

#include <chrono>

namespace
{
	// 프로그램이 정한 기준점부터 지난 시간을 초 단위로 돌려준다 (UE의 FPlatformTime::Seconds 역할)
	double GetSeconds()
	{
		using namespace std::chrono;
		return duration<double>(steady_clock::now().time_since_epoch()).count();
	}
}

void FEngineLoop::Init(UEngine* InEngine)
{
	RHIInit();

	GEngine = InEngine;
	GEngine->Init();

	LastTime = GetSeconds();
}

void FEngineLoop::mainLoop()
{
	const double CurrentTime = GetSeconds();
	float DeltaTime = static_cast<float>(CurrentTime - LastTime);
	LastTime = CurrentTime;

	// 브레이크포인트에 오래 멈췄다 돌아오면 DeltaTime이 수십 초가 된다. 한 번에 튀지 않게 상한을 둔다
	if (DeltaTime > 0.1f)
	{
		DeltaTime = 0.1f;
	}

	GEngine->Tick(DeltaTime);
}

void FEngineLoop::Exit()
{
	delete GEngine;
	GEngine = nullptr;

	RHIExit();
}

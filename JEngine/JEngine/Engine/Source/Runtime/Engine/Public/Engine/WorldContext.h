#pragma once
#include "Engine/EngineTypes.h"

// 포인터로만 쓰므로 전방 선언으로 충분하다 (World.h를 include하면 순환 include가 생긴다)
class UWorld;

// 엔진이 월드 하나를 관리하려고 들고 있는 정보
class FWorldContext
{
public:
	UWorld* World = nullptr;
	EWorldType WorldType = EWorldType::None;

	void SetWorld(UWorld* InWorld) { World = InWorld; }

private:



};

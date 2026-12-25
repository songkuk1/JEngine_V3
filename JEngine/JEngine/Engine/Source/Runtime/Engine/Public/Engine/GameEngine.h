#pragma once
#include "Engine.h"
#include "RHIResources.h"

//게임 빌드용 엔진
class ENGINE_API GameEngine : public UEngine
{
public:
	virtual void Init() override;
	virtual void Tick(float deltaTime) override;
	virtual void DrawViewports() override;


};
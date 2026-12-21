#pragma once
#include "Engine/Engine.h"
#include "Engine/WorldContext.h"
#include "Containers/Containers.h"



//에디터용 엔진
class UEditorEngine :public UEngine
{
public:
	virtual void Init() override;
	virtual void Tick(float deltaTime) override;

private:
	
};
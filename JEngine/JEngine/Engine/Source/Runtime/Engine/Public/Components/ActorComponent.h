#pragma once

class UWorld;

class UActorComponent
{
private:
	//자신이 속한 월드
	UWorld* World;

	bool bRegistered = false;

	virtual void CreateRenderState() = 0;
	virtual void DestroyRenderState() = 0;


public:
	void RegisterComponentWithWorld(UWorld* InWorld);

	UWorld* GetWorld() { return World;}

};
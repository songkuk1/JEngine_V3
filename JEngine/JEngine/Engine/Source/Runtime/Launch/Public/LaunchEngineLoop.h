#pragma once

class UEngine;

class LAUNCH_API FEngineLoop
{
public:
	// 어떤 엔진(에디터/게임)을 쓸지는 exe가 정해서 넘긴다. 엔진 루프가 소유권을 가져간다.
	void Init(UEngine* InEngine);
	void mainLoop();

	// 엔진을 정리한다. 메인 루프가 끝난 뒤 한 번 부른다.
	void Exit();


private:
	void Tick();
	double LastTime = 0.0f;





};

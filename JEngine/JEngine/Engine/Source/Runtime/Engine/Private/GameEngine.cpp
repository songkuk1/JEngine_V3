#include "Engine/GameEngine.h"
#include "DynamicRHI.h"

void GameEngine::Init()
{
	// 엔진 객체는 밖(exe → FEngineLoop::Init)에서 만들어 넘긴다. 여기서는 자기 자신(this)만 초기화한다.



}

void GameEngine::Tick(float deltaTime)
{
	//월드 틱을 돌려서 그릴거 수집하고

	//뷰포트마다 그린다.
	DrawViewports();

}

void GameEngine::DrawViewports()
{
}

#include "EditorEngine.h"
#include "Engine/EngineTypes.h"
#include "Engine/World.h"


void UEditorEngine::Init()
{
	FWorldContext& InitialWorldContext = CreateNewWorldContext(EWorldType::Editor);

	InitialWorldContext.SetWorld(UWorld::CreateWorld(EWorldType::Editor));
}

void UEditorEngine::Tick(float deltaTime)
{
	for(auto& e : WorldContexts)
	{
		



	}


	//렌더링

}

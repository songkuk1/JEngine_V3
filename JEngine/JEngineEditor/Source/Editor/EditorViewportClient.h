#pragma once
#include "ViewportCameraTransform.h"
#include "Engine/SceneView.h"
#include "CoreTypes.h"

class FEditorViewportClient
{
	FViewportCameraTransform ViewportCameraTransform;
	//화각
	float ViewFOV = 90.0f;     
	float NearPlane = 0.1f;
	float FarPlane = 1000.0f;
	

public:
	FSceneView CalcSceneView(uint32 SizeX, uint32 SizeY);

	


};
#include "EditorViewportClient.h"


FSceneView FEditorViewportClient::CalcSceneView(uint32 SizeX,uint32 SizeY)
{
    FSceneView newSceneView;

    newSceneView.ViewMatrix = MakeViewMatrix(ViewportCameraTransform.Translation, ViewportCameraTransform.Rotation);

    newSceneView.ProjectionMatrix = MakePerspectiveMatrix(ViewFOV, static_cast<float>(SizeX) / static_cast<float>(SizeY), NearPlane, FarPlane);

    newSceneView.ViewProjectionMatrix = newSceneView.ViewMatrix * newSceneView.ProjectionMatrix;

    return newSceneView;
}

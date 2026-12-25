#pragma once

class UPrimitiveComponent;

class FSceneInterface
{

public:
    virtual ~FSceneInterface() = default;
    virtual void AddPrimitive(UPrimitiveComponent* Component) = 0;
    virtual void RemovePrimitive(UPrimitiveComponent* Component) = 0;

};

FSceneInterface* AllocateScene();
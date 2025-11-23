#pragma once

#include "math/Transform.h"

class DRenderer;

class AActor
{
protected:
    FTransform Transform;
    bool bIsActive;
    bool bPendingDestroy;

public:
    AActor();
    virtual ~AActor();

public:
    virtual void Update(double DeltaTime);
    virtual void SubmitRender(DRenderer *Renderer);

public:
    void Destroy();
    bool IsPendingDestroy() const;

public:
    const FTransform &GetTransform() const;
    void SetTransform(const FTransform &InTransform);
};

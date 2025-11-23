#pragma once

#include "math/Transform.h"

class DRenderer;

class AActor
{
protected:
    FTransform Transform;
    bool bIsActive;

public:
    AActor();
    virtual ~AActor();

public:
    virtual void Update(double DeltaTime);
    virtual void SubmitRender(DRenderer *Renderer);

public:
    const FTransform &GetTransform() const;
    void SetTransform(const FTransform &InTransform);
};

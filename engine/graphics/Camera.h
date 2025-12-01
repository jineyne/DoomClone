#pragma once

#include "math/Vector.h"
#include "math/Matrix.h"

class DCamera
{
private:
    FVector3 Position;
    FVector3 Front;
    FVector3 Up;

    FMatrix4 View;
    FMatrix4 Projection;

public:
    DCamera();

public:
    void SetPosition(const FVector3 &InPosition);
    void SetPerspective(float InFOVDegrees, float InAspect, float InNearPlane, float InFarPlane);
    void LookAt(const FVector3 &Target, const FVector3 &UpDirection);

public:
    const FMatrix4 &GetViewMatrix() const;
    const FMatrix4 &GetProjectionMatrix() const;
    const FVector3 &GetPosition() const;

private:
    void UpdateViewMatrix();
};

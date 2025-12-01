#include "graphics/Camera.h"

DCamera::DCamera()
    : Position(0.0f, 0.0f, 3.0f)
    , Front(0.0f, 0.0f, -1.0f)
    , Up(0.0f, 1.0f, 0.0f)
    , View()
    , Projection()
{
    UpdateViewMatrix();
}

void DCamera::SetPosition(const FVector3 &InPosition)
{
    Position = InPosition;
    UpdateViewMatrix();
}

void DCamera::SetPerspective(float InFOVDegrees, float InAspect, float InNearPlane, float InFarPlane)
{
    float Radians = InFOVDegrees * 3.1415926535f / 180.0f;
    Projection = FMatrix4::Perspective(Radians, InAspect, InNearPlane, InFarPlane);
}

void DCamera::LookAt(const FVector3 &Target, const FVector3 &UpDirection)
{
    Front = FVector3::Normalize(FVector3::Subtract(Target, Position));
    Up = FVector3::Normalize(UpDirection);
    UpdateViewMatrix();
}

const FMatrix4 &DCamera::GetViewMatrix() const
{
    return View;
}

const FMatrix4 &DCamera::GetProjectionMatrix() const
{
    return Projection;
}

const FVector3 &DCamera::GetPosition() const
{
    return Position;
}

void DCamera::UpdateViewMatrix()
{
    FVector3 Target(
        Position.X + Front.X,
        Position.Y + Front.Y,
        Position.Z + Front.Z);

    View = FMatrix4::LookAt(Position, Target, Up);
}


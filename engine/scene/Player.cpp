#include "scene/Player.h"

#include <GLFW/glfw3.h>
#include <cmath>

#include "graphics/Camera.h"
#include "level/LevelCollision.h"
#include "window/Input.h"

APlayer::APlayer(DInput *InInput, DCamera *InCamera, const DLevelCollision *InCollision)
    : AActor()
    , Input(InInput)
    , Camera(InCamera)
    , Collision(InCollision)
    , MoveSpeed(3.0f)
    , RotationSpeed(2.0f)
    , YawRadians(0.0f)
{
}

APlayer::~APlayer()
{
}

void APlayer::Update(double DeltaTime)
{
    if (Input == 0)
    {
        return;
    }

    float Delta = static_cast<float>(DeltaTime);

    if (Input->IsKeyPressed(GLFW_KEY_Q))
    {
        YawRadians -= RotationSpeed * Delta;
    }
    if (Input->IsKeyPressed(GLFW_KEY_E))
    {
        YawRadians += RotationSpeed * Delta;
    }

    float SinYaw = static_cast<float>(std::sin(YawRadians));
    float CosYaw = static_cast<float>(std::cos(YawRadians));

    FVector3 Forward(SinYaw, 0.0f, -CosYaw);
    FVector3 Right(CosYaw, 0.0f, SinYaw);

    float MoveAmount = MoveSpeed * Delta;

    FVector3 Position = Transform.Position;
    FVector3 DesiredPosition = Position;

    if (Input->IsKeyPressed(GLFW_KEY_W))
    {
        DesiredPosition.X += Forward.X * MoveAmount;
        DesiredPosition.Z += Forward.Z * MoveAmount;
    }
    if (Input->IsKeyPressed(GLFW_KEY_S))
    {
        DesiredPosition.X -= Forward.X * MoveAmount;
        DesiredPosition.Z -= Forward.Z * MoveAmount;
    }
    if (Input->IsKeyPressed(GLFW_KEY_A))
    {
        DesiredPosition.X -= Right.X * MoveAmount;
        DesiredPosition.Z -= Right.Z * MoveAmount;
    }
    if (Input->IsKeyPressed(GLFW_KEY_D))
    {
        DesiredPosition.X += Right.X * MoveAmount;
        DesiredPosition.Z += Right.Z * MoveAmount;
    }

    if (Collision != 0)
    {
        Collision->ResolveMovement(Position, DesiredPosition);
    }
    else
    {
        Position = DesiredPosition;
    }

    Transform.Position = Position;

    FVector3 Euler(0.0f, YawRadians, 0.0f);
    Transform.SetRotationFromEuler(Euler);

    if (Camera != 0)
    {
        FVector3 CameraPosition(
            Position.X,
            Position.Y + 0.5f,
            Position.Z);
        Camera->SetPosition(CameraPosition);

        FVector3 Target(
            CameraPosition.X + Forward.X,
            CameraPosition.Y + Forward.Y,
            CameraPosition.Z + Forward.Z);

        FVector3 Up(0.0f, 1.0f, 0.0f);
        Camera->LookAt(Target, Up);
    }
}

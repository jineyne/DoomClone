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
    , PitchRadians(0.0f)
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

    double MouseDeltaX = 0.0;
    double MouseDeltaY = 0.0;
    Input->GetMouseDelta(MouseDeltaX, MouseDeltaY);

    float MouseSensitivity = 0.002f;
    YawRadians += static_cast<float>(MouseDeltaX) * MouseSensitivity;

    PitchRadians -= static_cast<float>(MouseDeltaY) * MouseSensitivity;
    const float PitchLimit = 1.4f;
    if (PitchRadians > PitchLimit)
    {
        PitchRadians = PitchLimit;
    }
    if (PitchRadians < -PitchLimit)
    {
        PitchRadians = -PitchLimit;
    }

    float SinYaw = static_cast<float>(std::sin(YawRadians));
    float CosYaw = static_cast<float>(std::cos(YawRadians));
    float SinPitch = static_cast<float>(std::sin(PitchRadians));
    float CosPitch = static_cast<float>(std::cos(PitchRadians));

    FVector3 Forward(
        CosPitch * SinYaw,
        SinPitch,
        -CosPitch * CosYaw);

    FVector3 FlatForward(Forward.X, 0.0f, Forward.Z);
    float FlatLengthSq = FlatForward.X * FlatForward.X + FlatForward.Z * FlatForward.Z;
    if (FlatLengthSq > 0.0001f)
    {
        float InvLen = 1.0f / static_cast<float>(std::sqrt(FlatLengthSq));
        FlatForward.X *= InvLen;
        FlatForward.Z *= InvLen;
    }

    FVector3 Right(CosYaw, 0.0f, SinYaw);

    float MoveAmount = MoveSpeed * Delta;

    FVector3 Position = Transform.Position;
    FVector3 DesiredPosition = Position;

    if (Input->IsKeyPressed(GLFW_KEY_W))
    {
        DesiredPosition.X += FlatForward.X * MoveAmount;
        DesiredPosition.Z += FlatForward.Z * MoveAmount;
    }
    if (Input->IsKeyPressed(GLFW_KEY_S))
    {
        DesiredPosition.X -= FlatForward.X * MoveAmount;
        DesiredPosition.Z -= FlatForward.Z * MoveAmount;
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

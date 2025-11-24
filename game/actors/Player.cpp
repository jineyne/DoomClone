#include "actors/Player.h"

#include <GLFW/glfw3.h>
#include <cmath>

#include "GameScene.h"
#include "KeyActor.h"
#include "graphics/Camera.h"
#include "level/LevelCollision.h"
#include "window/Input.h"

APlayer::APlayer(DInput *InInput, DCamera *InCamera, const DLevelCollision *InCollision, DGameScene *InGameScene)
    : AActor()
    , Input(InInput)
    , Camera(InCamera)
    , Collision(InCollision)
    , GameScene(InGameScene)
    , BaseMoveSpeed(2.0f)
    , CurrentMoveSpeed(0.0f)
    , RotationSpeed(2.0f)
    , YawRadians(0.0f)
    , PitchRadians(0.0f)
    , MouseSensitivity(0.0015f)
    , Acceleration(8.0f)
    , Deceleration(10.0f)
    , WalkTime(0.0f)
    , bWasFirePressed(false)
    , bWasInteractPressed(false)
    , Health(100.0f)
    , MaxHealth(100.0f)
    , Ammo(30)
    , MaxAmmo(30)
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

    YawRadians += static_cast<float>(MouseDeltaX) * MouseSensitivity;

    PitchRadians -= static_cast<float>(MouseDeltaY) * MouseSensitivity;
    const float PitchLimit = 1.0f;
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

    FVector3 Position = Transform.Position;
    FVector3 DesiredPosition = Position;
    FVector3 MoveDirection(0.0f, 0.0f, 0.0f);

    if (Input->IsKeyPressed(GLFW_KEY_W))
    {
        MoveDirection.X += FlatForward.X;
        MoveDirection.Z += FlatForward.Z;
    }
    if (Input->IsKeyPressed(GLFW_KEY_S))
    {
        MoveDirection.X -= FlatForward.X;
        MoveDirection.Z -= FlatForward.Z;
    }
    if (Input->IsKeyPressed(GLFW_KEY_A))
    {
        MoveDirection.X -= Right.X;
        MoveDirection.Z -= Right.Z;
    }
    if (Input->IsKeyPressed(GLFW_KEY_D))
    {
        MoveDirection.X += Right.X;
        MoveDirection.Z += Right.Z;
    }

    bool bHasInput = (MoveDirection.X != 0.0f || MoveDirection.Z != 0.0f);

    if (bHasInput)
    {
        float LenSq = MoveDirection.X * MoveDirection.X + MoveDirection.Z * MoveDirection.Z;
        if (LenSq > 0.0001f)
        {
            float InvLen = 1.0f / static_cast<float>(std::sqrt(LenSq));
            MoveDirection.X *= InvLen;
            MoveDirection.Z *= InvLen;
        }
    }

    float TargetSpeed = bHasInput ? BaseMoveSpeed : 0.0f;

    if (CurrentMoveSpeed < TargetSpeed)
    {
        CurrentMoveSpeed += Acceleration * Delta;
        if (CurrentMoveSpeed > TargetSpeed)
        {
            CurrentMoveSpeed = TargetSpeed;
        }
    }
    else if (CurrentMoveSpeed > TargetSpeed)
    {
        CurrentMoveSpeed -= Deceleration * Delta;
        if (CurrentMoveSpeed < TargetSpeed)
        {
            CurrentMoveSpeed = TargetSpeed;
        }
    }

    if (CurrentMoveSpeed < 0.0f)
    {
        CurrentMoveSpeed = 0.0f;
    }

    FVector3 Velocity(
        MoveDirection.X * CurrentMoveSpeed,
        0.0f,
        MoveDirection.Z * CurrentMoveSpeed);

    DesiredPosition.X += Velocity.X * Delta;
    DesiredPosition.Z += Velocity.Z * Delta;

    if (Collision != 0)
    {
        Collision->ResolveMovement(Position, DesiredPosition);

        float FloorHeight = 0.0f;
        if (Collision->GetFloorHeightAtPosition(Position, FloorHeight))
        {
            const float FeetOffset = 1.0f;
            Position.Y = FloorHeight + FeetOffset;
        }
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
        float BobOffset = 0.0f;
        if (CurrentMoveSpeed > 0.01f && bHasInput)
        {
            float NormalizedSpeed = CurrentMoveSpeed / BaseMoveSpeed;
            WalkTime += Delta * NormalizedSpeed * 8.0f;
            BobOffset = static_cast<float>(std::sin(WalkTime)) * 0.03f;
        }
        else
        {
            WalkTime = 0.0f;
        }

        FVector3 CameraPosition(
            Position.X,
            Position.Y + 0.5f + BobOffset,
            Position.Z);
        Camera->SetPosition(CameraPosition);

        FVector3 Target(
            CameraPosition.X + Forward.X,
            CameraPosition.Y + Forward.Y,
            CameraPosition.Z + Forward.Z);

        FVector3 Up(0.0f, 1.0f, 0.0f);
        Camera->LookAt(Target, Up);

        bool bIsFirePressed = Input->IsMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT);
        bool bFireJustPressed = bIsFirePressed && !bWasFirePressed;
        bWasFirePressed = bIsFirePressed;

        if (bFireJustPressed && GameScene != 0)
        {
            if (Ammo <= 0)
            {
                GameScene->ShowHudMessage("Out of ammo", 1.0);
            }
            else
            {
                Ammo -= 1;

                FVector3 Origin = CameraPosition;
                FVector3 Direction = Forward;

                float LengthSq = Direction.X * Direction.X + Direction.Y * Direction.Y + Direction.Z * Direction.Z;
                if (LengthSq > 0.0001f)
                {
                    float InvLen = 1.0f / static_cast<float>(std::sqrt(LengthSq));
                    Direction.X *= InvLen;
                    Direction.Y *= InvLen;
                    Direction.Z *= InvLen;
                }

                const float MaxDistance = 20.0f;
                const float Damage = 25.0f;

                GameScene->ApplyHitscanDamage(Origin, Direction, MaxDistance, Damage);
            }
        }

        bool bIsInteractPressed = Input->IsKeyPressed(GLFW_KEY_E);
        bool bInteractJustPressed = bIsInteractPressed && !bWasInteractPressed;
        bWasInteractPressed = bIsInteractPressed;

        if (GameScene != 0 && bInteractJustPressed)
        {
            const float InteractDistance = 2.0f;

            // First try to pick up nearest key
            AKeyActor *Key = GameScene->FindNearestKey(Position, InteractDistance);
            if (Key != 0)
            {
                Key->Collect(this);
            }
            else
            {
                // If no key nearby, interact with nearest door
                FDoorState *Door = GameScene->FindNearestDoor(Position, InteractDistance);
                if (Door != 0)
                {
                    if (!Door->bLocked || HasKey(Door->RequiredKey))
                    {
                        GameScene->ToggleDoorByTag(Door->Tag);
                        Door->bLocked = false;
                    }
                    else
                    {
                        if (!Door->RequiredKey.empty())
                        {
                            GameScene->ShowHudMessage("Door is locked: \"" + Door->RequiredKey + "\" require", 2.0);
                        }
                        else
                        {
                            GameScene->ShowHudMessage("Door is locked", 2.0);
                        }
                    }
                }
            }
        }
    }
}

void APlayer::AddKey(const std::string &KeyId)
{
    if (KeyId.empty())
    {
        return;
    }

    if (HasKey(KeyId))
    {
        return;
    }

    Keys.push_back(KeyId);
}

bool APlayer::HasKey(const std::string &KeyId) const
{
    if (KeyId.empty())
    {
        return true;
    }

    for (size_t Index = 0; Index < Keys.size(); ++Index)
    {
        if (Keys[Index] == KeyId)
        {
            return true;
        }
    }

    return false;
}

float APlayer::GetHealth() const
{
    return Health;
}

float APlayer::GetMaxHealth() const
{
    return MaxHealth;
}

int APlayer::GetAmmo() const
{
    return Ammo;
}

int APlayer::GetMaxAmmo() const
{
    return MaxAmmo;
}

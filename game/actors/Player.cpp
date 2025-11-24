#include "actors/Player.h"

#include <GLFW/glfw3.h>
#include <cmath>

#include "GameScene.h"
#include "KeyActor.h"
#include "graphics/Camera.h"
#include "physics/PhysicsWorld.h"
#include "window/Input.h"

#define CLAMP(x, min, max) ((x) < (min) ? (min) : ((x) > (max) ? (max) : (x)))

APlayer::APlayer(DInput *InInput, DCamera *InCamera, const DPhysicsWorld *InPhysicsWorld, DGameScene *InGameScene)
    : AActor()
    , Input(InInput)
    , Camera(InCamera)
    , PhysicsWorld(InPhysicsWorld)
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
    , SmoothedBobOffset(0.0f)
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

    FCharacterMoveResult MoveResult;
    bool bHasMoveResult = false;

    if (PhysicsWorld != 0)
    {
        FCharacterMoveInput MoveInput;
        MoveInput.DeltaTime = Delta;
        MoveInput.BaseMoveSpeed = BaseMoveSpeed;
        MoveInput.Acceleration = Acceleration;
        MoveInput.Deceleration = Deceleration;
        MoveInput.CurrentSpeed = CurrentMoveSpeed;
        MoveInput.ForwardXZ = FlatForward;
        MoveInput.RightXZ = FVector3(Right.X, 0.0f, Right.Z);
        MoveInput.bMoveForward = Input->IsKeyPressed(GLFW_KEY_W);
        MoveInput.bMoveBackward = Input->IsKeyPressed(GLFW_KEY_S);
        MoveInput.bMoveLeft = Input->IsKeyPressed(GLFW_KEY_A);
        MoveInput.bMoveRight = Input->IsKeyPressed(GLFW_KEY_D);

        PhysicsWorld->ComputeCharacterMovement(MoveInput, Position, WalkTime, MoveResult);
        bHasMoveResult = true;

        Transform.Position = MoveResult.Position;
        CurrentMoveSpeed = MoveResult.CurrentSpeed;
        WalkTime = MoveResult.WalkTime;
    }

    FVector3 Euler(0.0f, YawRadians, 0.0f);
    Transform.SetRotationFromEuler(Euler);

    if (Camera != 0)
    {
        float BobOffset = bHasMoveResult ? MoveResult.BobOffset : 0.0f;

        const float BobSmoothSpeed = 8.0f;
        SmoothedBobOffset = SmoothedBobOffset + (BobOffset - SmoothedBobOffset) * (Delta * BobSmoothSpeed);

        float SpeedRatio = CurrentMoveSpeed / BaseMoveSpeed;
        SpeedRatio = CLAMP(SpeedRatio, 0.0f, 1.0f);

        float FinalBob = SmoothedBobOffset * SpeedRatio;

        FVector3 CameraPosition(
            Position.X,
            Position.Y + 0.5f + FinalBob,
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

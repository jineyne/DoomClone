#include "physics/CharacterMovement.h"

#include <cmath>

#include "physics/LevelCollision.h"

void DCharacterMovement::ComputeMovement(const FCharacterMoveInput &Input,
                                         const FVector3 &CurrentPosition,
                                         const DLevelCollision *Collision,
                                         float CurrentWalkTime,
                                         FCharacterMoveResult &OutResult)
{
    float Delta = Input.DeltaTime;

    FVector3 Position = CurrentPosition;
    FVector3 DesiredPosition = Position;
    FVector3 MoveDirection(0.0f, 0.0f, 0.0f);

    if (Input.bMoveForward)
    {
        MoveDirection.X += Input.ForwardXZ.X;
        MoveDirection.Z += Input.ForwardXZ.Z;
    }
    if (Input.bMoveBackward)
    {
        MoveDirection.X -= Input.ForwardXZ.X;
        MoveDirection.Z -= Input.ForwardXZ.Z;
    }
    if (Input.bMoveLeft)
    {
        MoveDirection.X -= Input.RightXZ.X;
        MoveDirection.Z -= Input.RightXZ.Z;
    }
    if (Input.bMoveRight)
    {
        MoveDirection.X += Input.RightXZ.X;
        MoveDirection.Z += Input.RightXZ.Z;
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

    float CurrentSpeed = Input.CurrentSpeed;
    float TargetSpeed = bHasInput ? Input.BaseMoveSpeed : 0.0f;

    if (CurrentSpeed < TargetSpeed)
    {
        CurrentSpeed += Input.Acceleration * Delta;
        if (CurrentSpeed > TargetSpeed)
        {
            CurrentSpeed = TargetSpeed;
        }
    }
    else if (CurrentSpeed > TargetSpeed)
    {
        CurrentSpeed -= Input.Deceleration * Delta;
        if (CurrentSpeed < TargetSpeed)
        {
            CurrentSpeed = TargetSpeed;
        }
    }

    if (CurrentSpeed < 0.0f)
    {
        CurrentSpeed = 0.0f;
    }

    FVector3 Velocity(
        MoveDirection.X * CurrentSpeed,
        0.0f,
        MoveDirection.Z * CurrentSpeed);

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

    float WalkTime = CurrentWalkTime;
    float BobOffset = 0.0f;

    if (CurrentSpeed > 0.01f && bHasInput)
    {
        float NormalizedSpeed = 0.0f;
        if (Input.BaseMoveSpeed > 0.0f)
        {
            NormalizedSpeed = CurrentSpeed / Input.BaseMoveSpeed;
        }
        WalkTime += Delta * NormalizedSpeed * 8.0f;
        BobOffset = static_cast<float>(std::sin(WalkTime)) * 0.03f;
    }
    else
    {
        WalkTime = 0.0f;
    }

    OutResult.Position = Position;
    OutResult.CurrentSpeed = CurrentSpeed;
    OutResult.BobOffset = BobOffset;
    OutResult.WalkTime = WalkTime;
}


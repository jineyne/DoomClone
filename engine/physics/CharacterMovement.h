#pragma once

#include "math/Vector.h"

class DLevelCollision;

struct FCharacterMoveInput
{
public:
    float DeltaTime;

    float BaseMoveSpeed;
    float Acceleration;
    float Deceleration;
    float CurrentSpeed;

    FVector3 ForwardXZ;
    FVector3 RightXZ;

    bool bMoveForward;
    bool bMoveBackward;
    bool bMoveLeft;
    bool bMoveRight;

public:
    FCharacterMoveInput()
        : DeltaTime(0.0f)
        , BaseMoveSpeed(0.0f)
        , Acceleration(0.0f)
        , Deceleration(0.0f)
        , CurrentSpeed(0.0f)
        , ForwardXZ()
        , RightXZ()
        , bMoveForward(false)
        , bMoveBackward(false)
        , bMoveLeft(false)
        , bMoveRight(false)
    {
    }
};

struct FCharacterMoveResult
{
public:
    FVector3 Position;
    float CurrentSpeed;
    float BobOffset;
    float WalkTime;

public:
    FCharacterMoveResult()
        : Position()
        , CurrentSpeed(0.0f)
        , BobOffset(0.0f)
        , WalkTime(0.0f)
    {
    }
};

class DCharacterMovement
{
public:
    static void ComputeMovement(const FCharacterMoveInput &Input,
                                const FVector3 &CurrentPosition,
                                const DLevelCollision *Collision,
                                float CurrentWalkTime,
                                FCharacterMoveResult &OutResult);
};


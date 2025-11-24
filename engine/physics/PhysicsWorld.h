#pragma once

#include "physics/CharacterMovement.h"

struct FRaycastHit
{
public:
    bool bHit;
    float Distance;
    FVector3 Position;
    FVector3 Normal;
    int HitEntityId;

public:
    FRaycastHit()
        : bHit(false)
        , Distance(0.0f)
        , Position()
        , Normal()
        , HitEntityId(-1)
    {
    }
};

class DPhysicsWorld
{
public:
    virtual ~DPhysicsWorld()
    {
    }

public:
    virtual void Tick(float DeltaTime) = 0;

public:
    virtual void ResolveMovement(FVector3 &Position, const FVector3 &DesiredPosition) const = 0;
    // Samples ground height directly below/at the given position.
    virtual bool SampleGround(const FVector3 &Position, float &OutHeight) const = 0;
    virtual bool HasLineOfSight(const FVector3 &From, const FVector3 &To) const = 0;

public:
    virtual void ComputeCharacterMovement(const FCharacterMoveInput &Input,
                                          const FVector3 &CurrentPosition,
                                          float CurrentWalkTime,
                                          FCharacterMoveResult &OutResult) const = 0;

public:
    virtual bool Raycast(const FVector3 &Origin,
                         const FVector3 &Direction,
                         float MaxDistance,
                         FRaycastHit &OutHit) const = 0;
};

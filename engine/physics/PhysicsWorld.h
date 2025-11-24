#pragma once

#include "physics/CharacterMovement.h"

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
    virtual bool GetFloorHeightAtPosition(const FVector3 &Position, float &OutFloorHeight) const = 0;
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
                         FVector3 &OutHitPosition) const = 0;
};


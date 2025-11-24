#pragma once

#include "physics/PhysicsWorld.h"
#include "physics/LevelCollision.h"

class DSimplePhysicsWorld : public DPhysicsWorld
{
private:
    DLevelCollision CollisionWorld;

public:
    DSimplePhysicsWorld(const DLevelGeometry *Geometry, float CapsuleRadius, const IDoorQuery *DoorQuery);

public:
    virtual void Tick(float DeltaTime) override;

public:
    virtual void ResolveMovement(FVector3 &Position, const FVector3 &DesiredPosition) const override;
    virtual bool GetFloorHeightAtPosition(const FVector3 &Position, float &OutFloorHeight) const override;
    virtual bool HasLineOfSight(const FVector3 &From, const FVector3 &To) const override;

public:
    virtual void ComputeCharacterMovement(const FCharacterMoveInput &Input,
                                          const FVector3 &CurrentPosition,
                                          float CurrentWalkTime,
                                          FCharacterMoveResult &OutResult) const override;

public:
    virtual bool Raycast(const FVector3 &Origin,
                         const FVector3 &Direction,
                         float MaxDistance,
                         FVector3 &OutHitPosition) const override;
};


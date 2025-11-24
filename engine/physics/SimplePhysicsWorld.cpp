#include "physics/SimplePhysicsWorld.h"

#include "level/LevelGeometry.h"
#include "physics/Raycast.h"

DSimplePhysicsWorld::DSimplePhysicsWorld(const DLevelGeometry *Geometry, float CapsuleRadius, const IDoorQuery *DoorQuery)
    : CollisionWorld(Geometry, CapsuleRadius, DoorQuery)
{
}

void DSimplePhysicsWorld::Tick(float DeltaTime)
{
    (void)DeltaTime;
}

void DSimplePhysicsWorld::ResolveMovement(FVector3 &Position, const FVector3 &DesiredPosition) const
{
    CollisionWorld.ResolveMovement(Position, DesiredPosition);
}

bool DSimplePhysicsWorld::SampleGround(const FVector3 &Position, float &OutHeight) const
{
    return CollisionWorld.GetFloorHeightAtPosition(Position, OutHeight);
}

bool DSimplePhysicsWorld::HasLineOfSight(const FVector3 &From, const FVector3 &To) const
{
    return CollisionWorld.HasLineOfSight(From, To);
}

void DSimplePhysicsWorld::ComputeCharacterMovement(const FCharacterMoveInput &Input,
                                                   const FVector3 &CurrentPosition,
                                                   float CurrentWalkTime,
                                                   FCharacterMoveResult &OutResult) const
{
    DCharacterMovement::ComputeMovement(Input, CurrentPosition, &CollisionWorld, CurrentWalkTime, OutResult);
}

bool DSimplePhysicsWorld::Raycast(const FVector3 &Origin,
                                  const FVector3 &Direction,
                                  float MaxDistance,
                                  FRaycastHit &OutHit) const
{
    return DRaycast::RaycastLevel(CollisionWorld.GetGeometry(),
                                  CollisionWorld.GetDoorQuery(),
                                  Origin,
                                  Direction,
                                  MaxDistance,
                                  OutHit);
}

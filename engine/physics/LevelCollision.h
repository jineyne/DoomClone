#pragma once

#include "math/Vector.h"

class DLevelGeometry;

class IDoorQuery
{
public:
    virtual ~IDoorQuery()
    {
    }

public:
    virtual bool IsDoorClosed(int LinedefIndex) const = 0;
};

class DLevelCollision
{
private:
    const DLevelGeometry *Geometry;
    const IDoorQuery *DoorQuery;
    float PlayerRadius;
    static const float MAX_STEP_HEIGHT;

public:
    DLevelCollision(const DLevelGeometry *InGeometry, float InPlayerRadius, const IDoorQuery *InDoorQuery);

public:
    void ResolveMovement(FVector3 &Position, const FVector3 &DesiredPosition) const;
    bool GetFloorHeightAtPosition(const FVector3 &Position, float &OutFloorHeight) const;
    bool HasLineOfSight(const FVector3 &From, const FVector3 &To) const;

public:
    const DLevelGeometry *GetGeometry() const { return Geometry; }
    const IDoorQuery *GetDoorQuery() const { return DoorQuery; }
};

#pragma once

#include "math/Vector.h"

class DLevelGeometry;

class DLevelCollision
{
private:
    const DLevelGeometry *Geometry;
    float PlayerRadius;
    static const float MAX_STEP_HEIGHT;

public:
    DLevelCollision(const DLevelGeometry *InGeometry, float InPlayerRadius);

public:
    void ResolveMovement(FVector3 &Position, const FVector3 &DesiredPosition) const;
    bool GetFloorHeightAtPosition(const FVector3 &Position, float &OutFloorHeight) const;
};

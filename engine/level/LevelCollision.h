#pragma once

#include "math/Vector.h"

class DLevelGeometry;

class DLevelCollision
{
private:
    const DLevelGeometry *Geometry;
    float PlayerRadius;

public:
    DLevelCollision(const DLevelGeometry *InGeometry, float InPlayerRadius);

public:
    void ResolveMovement(FVector3 &Position, const FVector3 &DesiredPosition) const;
};

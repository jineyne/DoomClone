#pragma once

#include "math/Vector.h"

class DLevelGeometry;
class IDoorQuery;

class FRaycastHit;

class DRaycast
{
public:
    static bool RaycastLevel(const DLevelGeometry *Geometry,
                             const IDoorQuery *DoorQuery,
                             const FVector3 &Origin,
                             const FVector3 &Direction,
                             float MaxDistance,
                             FRaycastHit &OutHit);
};

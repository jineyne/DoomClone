#pragma once

#include "math/Vector.h"

class DLevelMap;

class DLevelCollision
{
private:
    const DLevelMap *Level;
    float TileSize;
    float PlayerRadius;

public:
    DLevelCollision(const DLevelMap *InLevel, float InTileSize, float InPlayerRadius);

public:
    bool IsTileBlocked(int LayerIndex, int TileX, int TileY) const;
    void ResolveMovement(FVector3 &Position, const FVector3 &DesiredPosition) const;
};


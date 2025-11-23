#include "level/LevelCollision.h"

#include <cmath>

#include "level/LevelMap.h"

DLevelCollision::DLevelCollision(const DLevelMap *InLevel, float InTileSize, float InPlayerRadius)
    : Level(InLevel)
    , TileSize(InTileSize)
    , PlayerRadius(InPlayerRadius)
{
}

bool DLevelCollision::IsTileBlocked(int LayerIndex, int TileX, int TileY) const
{
    if (Level == 0)
    {
        return false;
    }

    const FLevelLayer *Layer = Level->GetLayer(LayerIndex);
    if (Layer == 0)
    {
        return false;
    }

    if (TileX < 0 || TileY < 0 || TileX >= Layer->Width || TileY >= Layer->Height)
    {
        return true;
    }

    const FLevelTile &Tile = Layer->GetTile(TileX, TileY);
    return Tile.bSolid;
}

void DLevelCollision::ResolveMovement(FVector3 &Position, const FVector3 &DesiredPosition) const
{
    if (Level == 0)
    {
        Position = DesiredPosition;
        return;
    }

    float NewX = DesiredPosition.X;
    float NewZ = DesiredPosition.Z;

    float OriginalX = Position.X;
    float OriginalZ = Position.Z;

    int LayerIndex = 0;

    auto IsAreaBlocked = [&](float TestX, float TestZ) -> bool
    {
        float MinX = TestX - PlayerRadius;
        float MaxX = TestX + PlayerRadius;
        float MinZ = TestZ - PlayerRadius;
        float MaxZ = TestZ + PlayerRadius;

        auto WorldToTile = [&](float Coord) -> int
        {
            return static_cast<int>(std::floor(Coord / TileSize + 0.5f));
        };

        int MinTileX = WorldToTile(MinX);
        int MaxTileX = WorldToTile(MaxX);
        int MinTileY = WorldToTile(MinZ);
        int MaxTileY = WorldToTile(MaxZ);

        for (int TileY = MinTileY; TileY <= MaxTileY; ++TileY)
        {
            for (int TileX = MinTileX; TileX <= MaxTileX; ++TileX)
            {
                if (IsTileBlocked(LayerIndex, TileX, TileY))
                {
                    return true;
                }
            }
        }

        return false;
    };

    bool bBlockedFull = IsAreaBlocked(NewX, NewZ);
    if (!bBlockedFull)
    {
        Position.X = NewX;
        Position.Z = NewZ;
        return;
    }

    bool bBlockedX = IsAreaBlocked(NewX, OriginalZ);
    if (!bBlockedX)
    {
        Position.X = NewX;
    }

    bool bBlockedZ = IsAreaBlocked(OriginalX, NewZ);
    if (!bBlockedZ)
    {
        Position.Z = NewZ;
    }
}

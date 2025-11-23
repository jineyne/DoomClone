#pragma once

#include <string>
#include <vector>

struct FLevelTile
{
public:
    bool bSolid;
    char Symbol;

public:
    FLevelTile()
        : bSolid(false)
        , Symbol('.')
    {
    }
};

struct FLevelLayer
{
public:
    int Width;
    int Height;
    std::vector<FLevelTile> Tiles;

public:
    FLevelLayer()
        : Width(0)
        , Height(0)
        , Tiles()
    {
    }

public:
    const FLevelTile &GetTile(int X, int Y) const;
};

class DLevelMap
{
private:
    int LayerCount;
    std::vector<FLevelLayer> Layers;
    int PlayerLayerIndex;
    int PlayerTileX;
    int PlayerTileY;

public:
    DLevelMap();

public:
    bool LoadFromFile(const char *Path);

public:
    int GetLayerCount() const;
    const FLevelLayer *GetLayer(int Index) const;

    bool HasPlayerSpawn() const;
    int GetPlayerLayer() const;
    int GetPlayerTileX() const;
    int GetPlayerTileY() const;
};


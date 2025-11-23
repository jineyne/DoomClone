#include "level/LevelMap.h"

#include <fstream>
#include <sstream>

const FLevelTile &FLevelLayer::GetTile(int X, int Y) const
{
    static FLevelTile Dummy;

    if (Width <= 0 || Height <= 0)
    {
        return Dummy;
    }

    if (X < 0 || X >= Width || Y < 0 || Y >= Height)
    {
        return Dummy;
    }

    int Index = Y * Width + X;
    if (Index < 0 || Index >= static_cast<int>(Tiles.size()))
    {
        return Dummy;
    }

    return Tiles[static_cast<size_t>(Index)];
}

DLevelMap::DLevelMap()
    : LayerCount(0)
    , Layers()
    , PlayerLayerIndex(-1)
    , PlayerTileX(0)
    , PlayerTileY(0)
{
}

bool DLevelMap::LoadFromFile(const char *Path)
{
    LayerCount = 0;
    Layers.clear();
    PlayerLayerIndex = -1;
    PlayerTileX = 0;
    PlayerTileY = 0;

    if (Path == 0)
    {
        return false;
    }

    std::ifstream File(Path);
    if (!File)
    {
        return false;
    }

    int DeclaredLayers = 0;
    int Width = 0;
    int Height = 0;

    std::string Line;

    while (std::getline(File, Line))
    {
        if (Line.empty())
        {
            continue;
        }

        std::istringstream Stream(Line);
        std::string Keyword;
        Stream >> Keyword;

        if (Keyword == "layers")
        {
            Stream >> DeclaredLayers;
        }
        else if (Keyword == "width")
        {
            Stream >> Width;
        }
        else if (Keyword == "height")
        {
            Stream >> Height;
        }

        if (DeclaredLayers > 0 && Width > 0 && Height > 0)
        {
            break;
        }
    }

    if (DeclaredLayers <= 0 || Width <= 0 || Height <= 0)
    {
        return false;
    }

    Layers.resize(static_cast<size_t>(DeclaredLayers));
    LayerCount = DeclaredLayers;

    for (int LayerIndex = 0; LayerIndex < DeclaredLayers; ++LayerIndex)
    {
        int CurrentLayer = -1;

        while (std::getline(File, Line))
        {
            if (Line.empty())
            {
                continue;
            }

            std::istringstream Stream(Line);
            std::string Keyword;
            Stream >> Keyword;

            if (Keyword == "layer")
            {
                Stream >> CurrentLayer;
                break;
            }
        }

        if (CurrentLayer < 0 || CurrentLayer >= DeclaredLayers)
        {
            return false;
        }

        FLevelLayer &Layer = Layers[static_cast<size_t>(CurrentLayer)];
        Layer.Width = Width;
        Layer.Height = Height;
        Layer.Tiles.clear();
        Layer.Tiles.resize(static_cast<size_t>(Width * Height));

        for (int Y = 0; Y < Height; ++Y)
        {
            if (!std::getline(File, Line))
            {
                return false;
            }

            if (static_cast<int>(Line.size()) < Width)
            {
                return false;
            }

            for (int X = 0; X < Width; ++X)
            {
                char Symbol = Line[static_cast<size_t>(X)];
                FLevelTile &Tile = Layer.Tiles[static_cast<size_t>(Y * Width + X)];
                Tile.Symbol = Symbol;

                if (Symbol == '#' || Symbol == 'P' || Symbol == 'p' || Symbol == '1' || Symbol == '2')
                {
                    Tile.bSolid = true;
                }
                else
                {
                    Tile.bSolid = false;
                }

                if (Symbol == '@' && PlayerLayerIndex < 0)
                {
                    PlayerLayerIndex = CurrentLayer;
                    PlayerTileX = X;
                    PlayerTileY = Y;
                }
            }
        }
    }

    return true;
}

int DLevelMap::GetLayerCount() const
{
    return LayerCount;
}

const FLevelLayer *DLevelMap::GetLayer(int Index) const
{
    if (Index < 0 || Index >= LayerCount)
    {
        return 0;
    }

    return &Layers[static_cast<size_t>(Index)];
}

bool DLevelMap::HasPlayerSpawn() const
{
    return PlayerLayerIndex >= 0;
}

int DLevelMap::GetPlayerLayer() const
{
    return PlayerLayerIndex;
}

int DLevelMap::GetPlayerTileX() const
{
    return PlayerTileX;
}

int DLevelMap::GetPlayerTileY() const
{
    return PlayerTileY;
}

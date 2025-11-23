#pragma once

#include <string>
#include <vector>

struct FMapVertex
{
public:
    float X;
    float Y;

public:
    FMapVertex()
        : X(0.0f)
        , Y(0.0f)
    {
    }

    FMapVertex(float InX, float InY)
        : X(InX)
        , Y(InY)
    {
    }
};

struct FLevelSector
{
public:
    float FloorHeight;
    float CeilingHeight;
    std::string FloorTexture;
    std::string CeilingTexture;
    std::string WallTexture;

public:
    FLevelSector()
        : FloorHeight(0.0f)
        , CeilingHeight(2.0f)
        , FloorTexture()
        , CeilingTexture()
        , WallTexture()
    {
    }
};

enum EDoorType
{
    Door_None = 0,
    Door_Vertical,
    Door_Sliding
};

struct FLevelLinedef
{
public:
    int Vertex1;
    int Vertex2;
    int FrontSector;
    int BackSector;
    bool bIsDoor;
    int DoorTag;
    EDoorType DoorType;
    float DoorSpeed;
    bool bLocked;
    std::string RequiredKey;

public:
    FLevelLinedef()
        : Vertex1(-1)
        , Vertex2(-1)
        , FrontSector(-1)
        , BackSector(-1)
        , bIsDoor(false)
        , DoorTag(-1)
        , DoorType(Door_None)
        , DoorSpeed(1.0f)
        , bLocked(false)
        , RequiredKey()
    {
    }
};

struct FLevelThing
{
public:
    float X;
    float Y;
    float Height;
    std::string Type;
    int Tag;

public:
    FLevelThing()
        : X(0.0f)
        , Y(0.0f)
        , Height(0.0f)
        , Type()
        , Tag(-1)
    {
    }
};

class DLevelGeometry
{
private:
    std::vector<FMapVertex> Vertices;
    std::vector<FLevelSector> Sectors;
    std::vector<FLevelLinedef> Linedefs;
    std::vector<FLevelThing> Things;

public:
    DLevelGeometry();

public:
    bool LoadFromFile(const char *Path);

public:
    const std::vector<FMapVertex> &GetVertices() const;
    const std::vector<FLevelSector> &GetSectors() const;
    const std::vector<FLevelLinedef> &GetLinedefs() const;
    const std::vector<FLevelThing> &GetThings() const;
};

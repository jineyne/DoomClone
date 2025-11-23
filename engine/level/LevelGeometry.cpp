#include "level/LevelGeometry.h"

#include <fstream>
#include <sstream>

DLevelGeometry::DLevelGeometry()
    : Vertices()
    , Sectors()
    , Linedefs()
    , Things()
{
}

bool DLevelGeometry::LoadFromFile(const char *Path)
{
    Vertices.clear();
    Sectors.clear();
    Linedefs.clear();
    Things.clear();

    if (Path == 0)
    {
        return false;
    }

    std::ifstream File(Path);
    if (!File)
    {
        return false;
    }

    std::string Line;

    int VertexCount = 0;
    int SectorCount = 0;
    int LinedefCount = 0;
    int ThingCount = 0;

    while (std::getline(File, Line))
    {
        if (Line.empty())
        {
            continue;
        }

        std::istringstream Stream(Line);
        std::string Keyword;
        Stream >> Keyword;

        if (Keyword == "vertices")
        {
            Stream >> VertexCount;
        }
        else if (Keyword == "vertex")
        {
            int Index = -1;
            float X = 0.0f;
            float Y = 0.0f;
            Stream >> Index >> X >> Y;
            if (Index >= 0)
            {
                if (static_cast<int>(Vertices.size()) <= Index)
                {
                    Vertices.resize(static_cast<size_t>(Index + 1));
                }
                Vertices[static_cast<size_t>(Index)] = FMapVertex(X, Y);
            }
        }
        else if (Keyword == "sectors")
        {
            Stream >> SectorCount;
        }
        else if (Keyword == "sector")
        {
            int Index = -1;
            float Floor = 0.0f;
            float Ceil = 2.0f;
            std::string FloorTex;
            std::string CeilTex;
            std::string WallTex;

            std::string Token;
            Stream >> Index;

            while (Stream >> Token)
            {
                if (Token == "floor")
                {
                    Stream >> Floor;
                }
                else if (Token == "ceil")
                {
                    Stream >> Ceil;
                }
                else if (Token == "floor_tex")
                {
                    Stream >> FloorTex;
                }
                else if (Token == "ceil_tex")
                {
                    Stream >> CeilTex;
                }
                else if (Token == "wall_tex")
                {
                    Stream >> WallTex;
                }
            }

            if (Index >= 0)
            {
                if (static_cast<int>(Sectors.size()) <= Index)
                {
                    Sectors.resize(static_cast<size_t>(Index + 1));
                }
                FLevelSector &Sector = Sectors[static_cast<size_t>(Index)];
                Sector.FloorHeight = Floor;
                Sector.CeilingHeight = Ceil;
                Sector.FloorTexture = FloorTex;
                Sector.CeilingTexture = CeilTex;
                Sector.WallTexture = WallTex;
            }
        }
        else if (Keyword == "linedefs")
        {
            Stream >> LinedefCount;
        }
        else if (Keyword == "line")
        {
            FLevelLinedef LineDef;

            Stream >> LineDef.Vertex1 >> LineDef.Vertex2;

            while (Stream >> Keyword)
            {
                if (Keyword == "front")
                {
                    Stream >> LineDef.FrontSector;
                }
                else if (Keyword == "back")
                {
                    Stream >> LineDef.BackSector;
                }
                else if (Keyword == "door")
                {
                    LineDef.bIsDoor = true;
                }
                else if (Keyword == "type")
                {
                    std::string TypeString;
                    Stream >> TypeString;
                    if (TypeString == "vertical")
                    {
                        LineDef.DoorType = Door_Vertical;
                    }
                    else if (TypeString == "sliding")
                    {
                        LineDef.DoorType = Door_Sliding;
                    }
                    else
                    {
                        LineDef.DoorType = Door_None;
                    }
                }
                else if (Keyword == "tag")
                {
                    Stream >> LineDef.DoorTag;
                }
                else if (Keyword == "speed")
                {
                    Stream >> LineDef.DoorSpeed;
                }
                else if (Keyword == "locked")
                {
                    LineDef.bLocked = true;
                }
                else if (Keyword == "key")
                {
                    Stream >> LineDef.RequiredKey;
                }
            }

            Linedefs.push_back(LineDef);
        }
        else if (Keyword == "things")
        {
            Stream >> ThingCount;
        }
        else if (Keyword == "thing")
        {
            FLevelThing Thing;
            Stream >> Thing.X >> Thing.Y >> Thing.Height >> Thing.Type;

            Thing.Tag = -1;
            int ParsedTag = -1;
            if (Stream >> ParsedTag)
            {
                Thing.Tag = ParsedTag;
            }
            Things.push_back(Thing);
        }
    }

    return !Vertices.empty() && !Sectors.empty();
}

const std::vector<FMapVertex> &DLevelGeometry::GetVertices() const
{
    return Vertices;
}

const std::vector<FLevelSector> &DLevelGeometry::GetSectors() const
{
    return Sectors;
}

const std::vector<FLevelLinedef> &DLevelGeometry::GetLinedefs() const
{
    return Linedefs;
}

const std::vector<FLevelThing> &DLevelGeometry::GetThings() const
{
    return Things;
}

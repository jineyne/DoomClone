#include "GameSceneBuilder.h"

#include "graphics/Camera.h"
#include <glad/glad.h>
#include "graphics/Mesh.h"
#include "graphics/ShaderProgram.h"
#include "graphics/Texture.h"
#include "physics/SimplePhysicsWorld.h"
#include "level/LevelGeometry.h"
#include "resource/ResourceManager.h"
#include "actors/Enemy.h"
#include "actors/DoorActor.h"
#include "actors/KeyActor.h"
#include "actors/Player.h"
#include "actors/StaticMapActor.h"
#include "window/Input.h"
#include "GameScene.h"
#include "graphics/stb_image.h"

#include <map>
#include <set>
#include <vector>
#include <cmath>

namespace
{
    struct FAtlasRect
    {
        int X;
        int Y;
        int Width;
        int Height;
        float OffsetU;
        float OffsetV;
        float ScaleU;
        float ScaleV;

        FAtlasRect()
            : X(0)
            , Y(0)
            , Width(0)
            , Height(0)
            , OffsetU(0.0f)
            , OffsetV(0.0f)
            , ScaleU(0.0f)
            , ScaleV(0.0f)
        {
        }
    };

    struct FVector2
    {
        float X;
        float Y;

        FVector2()
            : X(0.0f)
            , Y(0.0f)
        {
        }

        FVector2(float InX, float InY)
            : X(InX)
            , Y(InY)
        {
        }
    };

    struct FSectorBounds
    {
        float MinX;
        float MaxX;
        float MinY;
        float MaxY;
        bool bValid;

        FSectorBounds()
            : MinX(0.0f)
            , MaxX(0.0f)
            , MinY(0.0f)
            , MaxY(0.0f)
            , bValid(false)
        {
        }
    };

    struct FAtlasSource
    {
        std::string Id;
        std::string FullPath;
        int Width;
        int Height;
        int Channels;
        unsigned char *Pixels;

        FAtlasSource()
            : Id()
            , FullPath()
            , Width(0)
            , Height(0)
            , Channels(0)
            , Pixels(0)
        {
        }
    };

    bool BuildTextureAtlas(DResourceManager *Resources, const std::set<std::string> &TextureIds, DTexture *&OutAtlasTexture, std::map<std::string, FAtlasRect> &OutAtlasRects)
    {
        OutAtlasTexture = 0;
        OutAtlasRects.clear();

        if (Resources == 0 || TextureIds.empty())
        {
            return false;
        }

        std::vector<FAtlasSource> Sources;
        Sources.reserve(TextureIds.size());

        for (std::set<std::string>::const_iterator It = TextureIds.begin(); It != TextureIds.end(); ++It)
        {
            std::string FullPath;
            if (!Resources->GetAssetFullPath(*It, FullPath))
            {
                continue;
            }

            FAtlasSource Source;
            Source.Id = *It;
            Source.FullPath = FullPath;
            Source.Pixels = stbi_load(FullPath.c_str(), &Source.Width, &Source.Height, &Source.Channels, 0);

            if (Source.Pixels == 0 || Source.Width <= 0 || Source.Height <= 0)
            {
                continue;
            }

            Sources.push_back(Source);
        }

        if (Sources.empty())
        {
            return false;
        }

        const int ATLAS_WIDTH = 2048;
        int CurrentX = 0;
        int CurrentY = 0;
        int RowHeight = 0;
        int AtlasHeight = 0;

        for (size_t Index = 0; Index < Sources.size(); ++Index)
        {
            FAtlasSource &Source = Sources[Index];

            if (Source.Width > ATLAS_WIDTH)
            {
                Source.Width = ATLAS_WIDTH;
            }

            if (CurrentX + Source.Width > ATLAS_WIDTH)
            {
                CurrentX = 0;
                CurrentY += RowHeight;
                RowHeight = 0;
            }

            FAtlasRect Rect;
            Rect.X = CurrentX;
            Rect.Y = CurrentY;
            Rect.Width = Source.Width;
            Rect.Height = Source.Height;

            OutAtlasRects[Source.Id] = Rect;

            CurrentX += Source.Width;
            if (Source.Height > RowHeight)
            {
                RowHeight = Source.Height;
            }
        }

        AtlasHeight = CurrentY + RowHeight;

        OutAtlasTexture = new DTexture();
        if (!OutAtlasTexture->CreateBlank(ATLAS_WIDTH, AtlasHeight, 4))
        {
            delete OutAtlasTexture;
            OutAtlasTexture = 0;

            for (size_t Index = 0; Index < Sources.size(); ++Index)
            {
                if (Sources[Index].Pixels != 0)
                {
                    stbi_image_free(Sources[Index].Pixels);
                    Sources[Index].Pixels = 0;
                }
            }
            return false;
        }

        for (size_t Index = 0; Index < Sources.size(); ++Index)
        {
            const FAtlasSource &Source = Sources[Index];
            std::map<std::string, FAtlasRect>::iterator RectIt = OutAtlasRects.find(Source.Id);
            if (RectIt == OutAtlasRects.end())
            {
                continue;
            }

            OutAtlasTexture->UpdateRegion(RectIt->second.X, RectIt->second.Y, Source.Width, Source.Height, Source.Pixels, Source.Channels);
        }

        OutAtlasTexture->Bind(0);
        glGenerateMipmap(GL_TEXTURE_2D);

        for (size_t Index = 0; Index < Sources.size(); ++Index)
        {
            if (Sources[Index].Pixels != 0)
            {
                stbi_image_free(Sources[Index].Pixels);
            }
        }

        for (std::map<std::string, FAtlasRect>::iterator It = OutAtlasRects.begin(); It != OutAtlasRects.end(); ++It)
        {
            FAtlasRect &Rect = It->second;
            Rect.OffsetU = static_cast<float>(Rect.X) / static_cast<float>(ATLAS_WIDTH);
            Rect.OffsetV = static_cast<float>(Rect.Y) / static_cast<float>(AtlasHeight);
            Rect.ScaleU = static_cast<float>(Rect.Width) / static_cast<float>(ATLAS_WIDTH);
            Rect.ScaleV = static_cast<float>(Rect.Height) / static_cast<float>(AtlasHeight);
        }

        return true;
    }

    void AddQuad(std::vector<float> &Vertices, std::vector<unsigned int> &Indices, const FVector3 &P0, const FVector3 &P1, const FVector3 &P2, const FVector3 &P3, const FVector3 &Normal, const FVector2 &UV0, const FVector2 &UV1, const FVector2 &UV2, const FVector2 &UV3)
    {
        unsigned int StartIndex = static_cast<unsigned int>(Vertices.size() / 8);

        const FVector3 Positions[4] = {P0, P1, P2, P3};
        const FVector2 UVs[4] = {UV0, UV1, UV2, UV3};

        for (int i = 0; i < 4; ++i)
        {
            Vertices.push_back(Positions[i].X);
            Vertices.push_back(Positions[i].Y);
            Vertices.push_back(Positions[i].Z);

            Vertices.push_back(Normal.X);
            Vertices.push_back(Normal.Y);
            Vertices.push_back(Normal.Z);

            Vertices.push_back(UVs[i].X);
            Vertices.push_back(UVs[i].Y);
        }

        // Two triangles: 0-1-2, 2-3-0
        Indices.push_back(StartIndex + 0);
        Indices.push_back(StartIndex + 1);
        Indices.push_back(StartIndex + 2);

        Indices.push_back(StartIndex + 2);
        Indices.push_back(StartIndex + 3);
        Indices.push_back(StartIndex + 0);
    }

    void BuildCubeData(float *&OutVertices, int &OutVertexCount, unsigned int *&OutIndices, int &OutIndexCount)
    {
        static float CubeVertices[] = {
            // position          // normal           // texcoord
            // Front face
            -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f, 0.0f,
             0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f, 0.0f,
             0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f, 1.0f,
            -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f, 1.0f,

            // Back face
            -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 0.0f,
             0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 0.0f,
             0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 1.0f,
            -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,

            // Left face
            -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
            -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
            -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
            -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 1.0f,

            // Right face
             0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
             0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
             0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
             0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 1.0f,

            // Top face
            -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 0.0f,
             0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
             0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 1.0f,
            -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 1.0f,

            // Bottom face
            -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 1.0f,
             0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f,
             0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 0.0f,
            -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
        };

        static unsigned int CubeIndices[] = {
            0, 1, 2, 2, 3, 0,       // Front
            4, 5, 6, 6, 7, 4,       // Back
            8, 9, 10, 10, 11, 8,    // Left
            12, 13, 14, 14, 15, 12, // Right
            16, 17, 18, 18, 19, 16, // Top
            20, 21, 22, 22, 23, 20  // Bottom
        };

        OutVertices = CubeVertices;
        OutVertexCount = static_cast<int>(sizeof(CubeVertices) / sizeof(float));
        OutIndices = CubeIndices;
        OutIndexCount = static_cast<int>(sizeof(CubeIndices) / sizeof(unsigned int));
    }

    void BuildEnemyPlaneData(float *&OutVertices, int &OutVertexCount, unsigned int *&OutIndices, int &OutIndexCount)
    {
        static float PlaneVertices[] = {
            // position           // normal        // texcoord
            -0.5f, 0.0f, 0.0f,     0.0f, 0.0f, 1.0f,  0.0f, 0.0f,
             0.5f, 0.0f, 0.0f,     0.0f, 0.0f, 1.0f,  1.0f, 0.0f,
             0.5f, 1.0f, 0.0f,     0.0f, 0.0f, 1.0f,  1.0f, 1.0f,
            -0.5f, 1.0f, 0.0f,     0.0f, 0.0f, 1.0f,  0.0f, 1.0f,
        };

        static unsigned int PlaneIndices[] = {
            0, 1, 2,
            2, 3, 0
        };

        OutVertices = PlaneVertices;
        OutVertexCount = static_cast<int>(sizeof(PlaneVertices) / sizeof(float));
        OutIndices = PlaneIndices;
        OutIndexCount = static_cast<int>(sizeof(PlaneIndices) / sizeof(unsigned int));
    }

    void BuildQuadData(float *&OutVertices, int &OutVertexCount, unsigned int *&OutIndices, int &OutIndexCount)
    {
        static float QuadVertices[] = {
            // position          // normal        // texcoord
            -0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,  0.0f, 0.0f,
             0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,  1.0f, 0.0f,
             0.5f,  0.5f, 0.0f,   0.0f, 0.0f, 1.0f,  1.0f, 1.0f,
            -0.5f,  0.5f, 0.0f,   0.0f, 0.0f, 1.0f,  0.0f, 1.0f,
        };

        static unsigned int QuadIndices[] = {
            0, 1, 2,
            2, 3, 0
        };

        OutVertices = QuadVertices;
        OutVertexCount = static_cast<int>(sizeof(QuadVertices) / sizeof(float));
        OutIndices = QuadIndices;
        OutIndexCount = static_cast<int>(sizeof(QuadIndices) / sizeof(unsigned int));
    }

    const float DOOR_NORMAL_OFFSET = 0.01f;
}

DScene *CreateGameScene(DRenderer *Renderer, DResourceManager *Resources, DCamera *Camera, DInput *Input)
{
    (void)Renderer;

    DShaderProgram *Shader = Resources->CreateShaderFromFiles("basic", "shaders/basic.vert", "shaders/basic.frag");
    if (Shader == 0)
    {
        return 0;
    }

    float *CubeVertices = 0;
    int CubeVertexCount = 0;
    unsigned int *CubeIndices = 0;
    int CubeIndexCount = 0;
    BuildCubeData(CubeVertices, CubeVertexCount, CubeIndices, CubeIndexCount);

    DMesh *CubeMesh = new DMesh();
    if (!CubeMesh->Initialize(CubeVertices, CubeVertexCount, CubeIndices, CubeIndexCount))
    {
        delete CubeMesh;
        return 0;
    }

    DMesh *RegisteredCubeMesh = Resources->RegisterMesh("cube", CubeMesh);
    (void)RegisteredCubeMesh;

    float *EnemyVertices = 0;
    int EnemyVertexCount = 0;
    unsigned int *EnemyIndices = 0;
    int EnemyIndexCount = 0;
    BuildEnemyPlaneData(EnemyVertices, EnemyVertexCount, EnemyIndices, EnemyIndexCount);

    DMesh *EnemyMesh = new DMesh();
    if (!EnemyMesh->Initialize(EnemyVertices, EnemyVertexCount, EnemyIndices, EnemyIndexCount))
    {
        delete EnemyMesh;
        return 0;
    }

    DMesh *RegisteredEnemyMesh = Resources->RegisterMesh("enemy_plane", EnemyMesh);

    float *QuadVertices = 0;
    int QuadVertexCount = 0;
    unsigned int *QuadIndices = 0;
    int QuadIndexCount = 0;
    BuildQuadData(QuadVertices, QuadVertexCount, QuadIndices, QuadIndexCount);

    DMesh *QuadMesh = new DMesh();
    if (!QuadMesh->Initialize(QuadVertices, QuadVertexCount, QuadIndices, QuadIndexCount))
    {
        delete QuadMesh;
        return 0;
    }

    DMesh *RegisteredQuadMesh = Resources->RegisterMesh("quad", QuadMesh);
    (void)RegisteredQuadMesh;

    DGameScene *Scene = new DGameScene();
    Scene->SetCamera(Camera);

    DLevelGeometry *Geometry = new DLevelGeometry();
    std::string DoomLevelPath;
    if (Resources->GetAssetFullPath("levels/doom_test.txt", DoomLevelPath))
    {
        Geometry->LoadFromFile(DoomLevelPath.c_str());
    }

    const std::vector<FMapVertex> &Vertices = Geometry->GetVertices();
    const std::vector<FLevelSector> &Sectors = Geometry->GetSectors();
    const std::vector<FLevelLinedef> &Linedefs = Geometry->GetLinedefs();

    Scene->ReserveDoors(static_cast<int>(Linedefs.size()));

    // Precompute sector centers in XZ for later door offsets
    std::vector<FVector3> SectorCenters;
    SectorCenters.resize(Sectors.size());

    // Precompute sector bounds/centers
    std::vector<FSectorBounds> SectorBounds;
    SectorBounds.resize(Sectors.size());

    for (size_t SectorIndex = 0; SectorIndex < Sectors.size(); ++SectorIndex)
    {
        FSectorBounds Bounds;

        for (size_t LineIndex = 0; LineIndex < Linedefs.size(); ++LineIndex)
        {
            const FLevelLinedef &LineDef = Linedefs[LineIndex];
            if (LineDef.FrontSector != static_cast<int>(SectorIndex))
            {
                continue;
            }

            if (LineDef.Vertex1 < 0 || LineDef.Vertex1 >= static_cast<int>(Vertices.size()) ||
                LineDef.Vertex2 < 0 || LineDef.Vertex2 >= static_cast<int>(Vertices.size()))
            {
                continue;
            }

            const FMapVertex &V1 = Vertices[static_cast<size_t>(LineDef.Vertex1)];
            const FMapVertex &V2 = Vertices[static_cast<size_t>(LineDef.Vertex2)];

            float X1 = V1.X;
            float Y1 = V1.Y;
            float X2 = V2.X;
            float Y2 = V2.Y;

            if (!Bounds.bValid)
            {
                Bounds.MinX = X1;
                Bounds.MaxX = X1;
                Bounds.MinY = Y1;
                Bounds.MaxY = Y1;
                Bounds.bValid = true;
            }

            if (X1 < Bounds.MinX) Bounds.MinX = X1;
            if (X1 > Bounds.MaxX) Bounds.MaxX = X1;
            if (Y1 < Bounds.MinY) Bounds.MinY = Y1;
            if (Y1 > Bounds.MaxY) Bounds.MaxY = Y1;

            if (X2 < Bounds.MinX) Bounds.MinX = X2;
            if (X2 > Bounds.MaxX) Bounds.MaxX = X2;
            if (Y2 < Bounds.MinY) Bounds.MinY = Y2;
            if (Y2 > Bounds.MaxY) Bounds.MaxY = Y2;
        }

        if (Bounds.bValid)
        {
            float CenterX = 0.5f * (Bounds.MinX + Bounds.MaxX);
            float CenterZ = 0.5f * (Bounds.MinY + Bounds.MaxY);
            if (SectorIndex < SectorCenters.size())
            {
                SectorCenters[SectorIndex] = FVector3(CenterX, 0.0f, CenterZ);
            }
        }

        SectorBounds[SectorIndex] = Bounds;
    }

    // Gather textures used by static map geometry
    std::set<std::string> MapTextureIds;
    for (size_t SectorIndex = 0; SectorIndex < Sectors.size(); ++SectorIndex)
    {
        const FLevelSector &Sector = Sectors[SectorIndex];
        MapTextureIds.insert("textures/" + Sector.FloorTexture);
        MapTextureIds.insert("textures/" + Sector.CeilingTexture);
        MapTextureIds.insert("textures/" + Sector.WallTexture);
    }

    DTexture *AtlasTexture = 0;
    std::map<std::string, FAtlasRect> AtlasRects;
    BuildTextureAtlas(Resources, MapTextureIds, AtlasTexture, AtlasRects);
    if (AtlasTexture != 0)
    {
        Resources->RegisterTexture("map_atlas", AtlasTexture);
    }

    std::vector<float> MapVertices;
    std::vector<unsigned int> MapIndices;

    auto FindAtlas = [&AtlasRects](const std::string &Id) -> const FAtlasRect *
    {
        std::map<std::string, FAtlasRect>::const_iterator It = AtlasRects.find(Id);
        if (It == AtlasRects.end())
        {
            return 0;
        }
        return &It->second;
    };

    // Floors and ceilings
    for (size_t SectorIndex = 0; SectorIndex < Sectors.size(); ++SectorIndex)
    {
        const FLevelSector &Sector = Sectors[SectorIndex];
        const FSectorBounds &Bounds = SectorBounds[SectorIndex];
        if (!Bounds.bValid)
        {
            continue;
        }

        float MinX = Bounds.MinX;
        float MaxX = Bounds.MaxX;
        float MinZ = Bounds.MinY;
        float MaxZ = Bounds.MaxY;

        float Width = MaxX - MinX;
        float Depth = MaxZ - MinZ;

        FVector3 P0(MinX, Sector.FloorHeight, MinZ);
        FVector3 P1(MaxX, Sector.FloorHeight, MinZ);
        FVector3 P2(MaxX, Sector.FloorHeight, MaxZ);
        FVector3 P3(MinX, Sector.FloorHeight, MaxZ);

        std::string FloorTexPath = "textures/" + Sector.FloorTexture;
        const FAtlasRect *FloorRect = FindAtlas(FloorTexPath);
        if (FloorRect != 0)
        {
            FVector2 UV0(FloorRect->OffsetU, FloorRect->OffsetV);
            FVector2 UV1(FloorRect->OffsetU + FloorRect->ScaleU, FloorRect->OffsetV);
            FVector2 UV2(FloorRect->OffsetU + FloorRect->ScaleU, FloorRect->OffsetV + FloorRect->ScaleV);
            FVector2 UV3(FloorRect->OffsetU, FloorRect->OffsetV + FloorRect->ScaleV);

            AddQuad(MapVertices, MapIndices, P0, P1, P2, P3, FVector3(0.0f, 1.0f, 0.0f), UV0, UV1, UV2, UV3);
        }

        std::string CeilTexPath = "textures/" + Sector.CeilingTexture;
        const FAtlasRect *CeilRect = FindAtlas(CeilTexPath);
        if (CeilRect != 0)
        {
            FVector3 CP0(MinX, Sector.CeilingHeight, MinZ);
            FVector3 CP1(MaxX, Sector.CeilingHeight, MinZ);
            FVector3 CP2(MaxX, Sector.CeilingHeight, MaxZ);
            FVector3 CP3(MinX, Sector.CeilingHeight, MaxZ);

            FVector2 UV0(CeilRect->OffsetU, CeilRect->OffsetV);
            FVector2 UV1(CeilRect->OffsetU + CeilRect->ScaleU, CeilRect->OffsetV);
            FVector2 UV2(CeilRect->OffsetU + CeilRect->ScaleU, CeilRect->OffsetV + CeilRect->ScaleV);
            FVector2 UV3(CeilRect->OffsetU, CeilRect->OffsetV + CeilRect->ScaleV);

            AddQuad(MapVertices, MapIndices, CP0, CP3, CP2, CP1, FVector3(0.0f, -1.0f, 0.0f), UV0, UV3, UV2, UV1);
        }
    }

    // Walls (static, non-door)
    for (size_t LineIndex = 0; LineIndex < Linedefs.size(); ++LineIndex)
    {
        const FLevelLinedef &LineDef = Linedefs[LineIndex];

        if (LineDef.bIsDoor)
        {
            continue;
        }

        if (LineDef.FrontSector < 0 || LineDef.FrontSector >= static_cast<int>(Sectors.size()))
        {
            continue;
        }

        if (LineDef.Vertex1 < 0 || LineDef.Vertex1 >= static_cast<int>(Vertices.size()) ||
            LineDef.Vertex2 < 0 || LineDef.Vertex2 >= static_cast<int>(Vertices.size()))
        {
            continue;
        }

        const FLevelSector &FrontSector = Sectors[static_cast<size_t>(LineDef.FrontSector)];
        const FLevelSector *BackSectorPtr = 0;
        if (LineDef.BackSector >= 0 && LineDef.BackSector < static_cast<int>(Sectors.size()))
        {
            BackSectorPtr = &Sectors[static_cast<size_t>(LineDef.BackSector)];
        }

        const FMapVertex &V1 = Vertices[static_cast<size_t>(LineDef.Vertex1)];
        const FMapVertex &V2 = Vertices[static_cast<size_t>(LineDef.Vertex2)];

        float X1 = V1.X;
        float Z1 = V1.Y;
        float X2 = V2.X;
        float Z2 = V2.Y;

        float DX = X2 - X1;
        float DZ = Z2 - Z1;
        float Length = std::sqrt(DX * DX + DZ * DZ);
        if (Length <= 0.0001f)
        {
            continue;
        }

        float CenterX = 0.5f * (X1 + X2);
        float CenterZ = 0.5f * (Z1 + Z2);

        float NormalX = 0.0f;
        float NormalZ = 0.0f;
        float InvLength = 1.0f / Length;
        NormalX = -DZ * InvLength;
        NormalZ = DX * InvLength;

        if (LineDef.FrontSector >= 0 && LineDef.FrontSector < static_cast<int>(SectorCenters.size()))
        {
            const FVector3 &FrontCenter = SectorCenters[static_cast<size_t>(LineDef.FrontSector)];
            float ToFrontX = FrontCenter.X - CenterX;
            float ToFrontZ = FrontCenter.Z - CenterZ;
            float Dot = ToFrontX * NormalX + ToFrontZ * NormalZ;
            if (Dot < 0.0f)
            {
                NormalX = -NormalX;
                NormalZ = -NormalZ;
            }
        }

        FVector3 Normal(NormalX, 0.0f, NormalZ);

        auto AddWallSection = [&](float Bottom, float Top, const std::string &TexPath)
        {
            if (Top <= Bottom + 0.0001f)
            {
                return;
            }

            const FAtlasRect *Rect = FindAtlas(TexPath);
            if (Rect == 0)
            {
                return;
            }

            FVector3 P0(X1, Bottom, Z1);
            FVector3 P1(X2, Bottom, Z2);
            FVector3 P2(X2, Top, Z2);
            FVector3 P3(X1, Top, Z1);

            float Height = Top - Bottom;

            FVector2 UV0(Rect->OffsetU, Rect->OffsetV);
            FVector2 UV1(Rect->OffsetU + Rect->ScaleU, Rect->OffsetV);
            FVector2 UV2(Rect->OffsetU + Rect->ScaleU, Rect->OffsetV + Rect->ScaleV);
            FVector2 UV3(Rect->OffsetU, Rect->OffsetV + Rect->ScaleV);

            AddQuad(MapVertices, MapIndices, P0, P1, P2, P3, Normal, UV0, UV1, UV2, UV3);
        };

        if (BackSectorPtr == 0)
        {
            float Bottom = FrontSector.FloorHeight;
            float Top = FrontSector.CeilingHeight;
            std::string TexPath = "textures/" + FrontSector.WallTexture;
            AddWallSection(Bottom, Top, TexPath);
        }
        else
        {
            const FLevelSector &BackSector = *BackSectorPtr;

            float FrontCeil = FrontSector.CeilingHeight;
            float BackCeil = BackSector.CeilingHeight;

            float UpperTop = FrontCeil > BackCeil ? FrontCeil : BackCeil;
            float UpperBottom = FrontCeil > BackCeil ? BackCeil : FrontCeil;

            if (UpperTop > UpperBottom + 0.001f)
            {
                const FLevelSector &HighSector = (FrontCeil > BackCeil) ? FrontSector : BackSector;
                std::string TexPath = "textures/" + HighSector.WallTexture;
                AddWallSection(UpperBottom, UpperTop, TexPath);
            }

            float FrontFloor = FrontSector.FloorHeight;
            float BackFloor = BackSector.FloorHeight;

            float LowerTop = FrontFloor < BackFloor ? BackFloor : FrontFloor;
            float LowerBottom = FrontFloor < BackFloor ? FrontFloor : BackFloor;

            if (LowerTop > LowerBottom + 0.001f)
            {
                const FLevelSector &LowSector = (FrontFloor < BackFloor) ? FrontSector : BackSector;
                std::string TexPath = "textures/" + LowSector.WallTexture;
                AddWallSection(LowerBottom, LowerTop, TexPath);
            }
        }
    }

    if (!MapVertices.empty() && !MapIndices.empty() && AtlasTexture != 0)
    {
        DMesh *MapMesh = new DMesh();
        if (MapMesh->Initialize(&MapVertices[0], static_cast<int>(MapVertices.size()), &MapIndices[0], static_cast<int>(MapIndices.size())))
        {
            Resources->RegisterMesh("map_static", MapMesh);

            AStaticMapActor *MapActor = new AStaticMapActor(MapMesh, AtlasTexture, Shader);
            Scene->AddActor(MapActor);
        }
        else
        {
            delete MapMesh;
        }
    }

    FVector3 PlayerPosition(0.0f, 0.0f, 0.0f);
    const std::vector<FLevelThing> &Things = Geometry->GetThings();
    for (size_t ThingIndex = 0; ThingIndex < Things.size(); ++ThingIndex)
    {
        const FLevelThing &Thing = Things[ThingIndex];
        if (Thing.Type == "player_start")
        {
            PlayerPosition.X = Thing.X;
            PlayerPosition.Y = Thing.Height;
            PlayerPosition.Z = Thing.Y;
            break;
        }
    }

    // Spawn key actors from things (type: key_<id>)
    for (size_t ThingIndex = 0; ThingIndex < Things.size(); ++ThingIndex)
    {
        const FLevelThing &Thing = Things[ThingIndex];
        if (Thing.Type.size() > 4 && Thing.Type.find("key_") == 0)
        {
            std::string KeyId = Thing.Type.substr(4);

            DMesh *KeyMesh = Resources->GetMesh("cube");
            DTexture *KeyTexture = Resources->LoadTexture("textures/CRATE_1D.PNG");

            if (KeyMesh != 0 && KeyTexture != 0)
            {
                AKeyActor *KeyActor = new AKeyActor(KeyMesh, KeyTexture, Shader, Scene, KeyId);
                FTransform KeyTransform;
                KeyTransform.Position = FVector3(Thing.X, Thing.Height, Thing.Y);
                KeyTransform.Scale = FVector3(0.5f, 0.5f, 0.5f);
                KeyActor->SetTransform(KeyTransform);
                Scene->AddActor(KeyActor);
                Scene->AddKey(KeyActor);
            }
        }
    }

    // Spawn enemies from things (type: enemy_*)
    for (size_t ThingIndex = 0; ThingIndex < Things.size(); ++ThingIndex)
    {
        const FLevelThing &Thing = Things[ThingIndex];
        if (Thing.Type.size() >= 5 && Thing.Type.find("enemy") == 0)
        {
            DMesh *EnemyMesh = Resources->GetMesh("enemy_plane");
            DTexture *EnemyTexture = Resources->LoadTexture("textures/TECH_4E.PNG");

            if (EnemyMesh != 0 && EnemyTexture != 0)
            {
                AEnemy *EnemyActor = new AEnemy(EnemyMesh, EnemyTexture, Shader, Scene);
                FTransform EnemyTransform;
                EnemyTransform.Position = FVector3(Thing.X, Thing.Height, Thing.Y);
                EnemyTransform.Scale = FVector3(1.0f, 1.0f, 1.0f);
                EnemyActor->SetTransform(EnemyTransform);
                Scene->AddActor(EnemyActor);
                Scene->AddEnemy(EnemyActor);
            }
        }
    }

    // Door actors (dynamic)
    for (size_t LineIndex = 0; LineIndex < Linedefs.size(); ++LineIndex)
    {
        const FLevelLinedef &LineDef = Linedefs[LineIndex];

        if (LineDef.FrontSector < 0 || LineDef.FrontSector >= static_cast<int>(Sectors.size()))
        {
            continue;
        }

        if (LineDef.Vertex1 < 0 || LineDef.Vertex1 >= static_cast<int>(Vertices.size()) ||
            LineDef.Vertex2 < 0 || LineDef.Vertex2 >= static_cast<int>(Vertices.size()))
        {
            continue;
        }

        const FLevelSector &FrontSector = Sectors[static_cast<size_t>(LineDef.FrontSector)];
        const FLevelSector *BackSectorPtr = 0;
        if (LineDef.BackSector >= 0 && LineDef.BackSector < static_cast<int>(Sectors.size()))
        {
            BackSectorPtr = &Sectors[static_cast<size_t>(LineDef.BackSector)];
        }
        const FMapVertex &V1 = Vertices[static_cast<size_t>(LineDef.Vertex1)];
        const FMapVertex &V2 = Vertices[static_cast<size_t>(LineDef.Vertex2)];

        float X1 = V1.X;
        float Z1 = V1.Y;
        float X2 = V2.X;
        float Z2 = V2.Y;

        float DX = X2 - X1;
        float DZ = Z2 - Z1;
        float Length = std::sqrt(DX * DX + DZ * DZ);
        if (Length <= 0.0001f)
        {
            continue;
        }

        float CenterX = 0.5f * (X1 + X2);
        float CenterZ = 0.5f * (Z1 + Z2);

        if (LineDef.bIsDoor && BackSectorPtr != 0 && LineDef.DoorType != Door_None)
        {
            float FrontFloor = FrontSector.FloorHeight;
            float BackFloor = BackSectorPtr->FloorHeight;
            float FrontCeil = FrontSector.CeilingHeight;
            float BackCeil = BackSectorPtr->CeilingHeight;

            float FloorMin = (FrontFloor < BackFloor) ? FrontFloor : BackFloor;
            float CeilMax = (FrontCeil > BackCeil) ? FrontCeil : BackCeil;

            float CenterY = 0.5f * (FloorMin + CeilMax);
            float Height = CeilMax - FloorMin;

            std::string WallTexPath = "textures/" + FrontSector.WallTexture;
            DTexture *WallTexture = Resources->LoadTexture(WallTexPath);

            if (WallTexture != 0)
            {
                float NormalX = 0.0f;
                float NormalZ = 0.0f;
                if (Length > 0.0001f)
                {
                    float InvLength = 1.0f / Length;
                    NormalX = -DZ * InvLength;
                    NormalZ = DX * InvLength;
                }

                float OffsetX = CenterX;
                float OffsetZ = CenterZ;

                if (LineDef.FrontSector >= 0 && LineDef.FrontSector < static_cast<int>(SectorCenters.size()))
                {
                    const FVector3 &FrontCenter = SectorCenters[static_cast<size_t>(LineDef.FrontSector)];
                    FVector3 DoorCenter(CenterX, 0.0f, CenterZ);

                    float ToDoorX = DoorCenter.X - FrontCenter.X;
                    float ToDoorZ = DoorCenter.Z - FrontCenter.Z;

                    float Dot = ToDoorX * NormalX + ToDoorZ * NormalZ;
                    float OffsetSign = (Dot > 0.0f) ? -1.0f : 1.0f;

                    OffsetX = CenterX + NormalX * DOOR_NORMAL_OFFSET * OffsetSign;
                    OffsetZ = CenterZ + NormalZ * DOOR_NORMAL_OFFSET * OffsetSign;
                }

                FDoorState *DoorState = Scene->CreateDoorState();
                DoorState->LinedefIndex = static_cast<int>(LineIndex);
                DoorState->Tag = LineDef.DoorTag;
                DoorState->Type = LineDef.DoorType;
                DoorState->OpenAmount = 0.0f;
                DoorState->OpenSpeed = LineDef.DoorSpeed > 0.0f ? LineDef.DoorSpeed : 2.0f;
                DoorState->ClosedPosition = FVector3(OffsetX, CenterY, OffsetZ);
                DoorState->VerticalOpenHeight = Height + 0.5f;
                DoorState->bLocked = LineDef.bLocked;
                DoorState->RequiredKey = LineDef.RequiredKey;

                DoorState->SlideDirection = FVector3(0.0f, 0.0f, 0.0f);
                DoorState->SlideDistance = Length;

                if (Length > 0.0001f)
                {
                    float InvLength = 1.0f / Length;
                    float DirX = DX * InvLength;
                    float DirZ = DZ * InvLength;
                    DoorState->SlideDirection = FVector3(DirX, 0.0f, DirZ);
                }

                ADoorActor *DoorActor = new ADoorActor(QuadMesh, WallTexture, Shader, DoorState);

                FTransform DoorTransform;
                DoorTransform.Position = DoorState->ClosedPosition;
                DoorTransform.Scale = FVector3(Length, Height, 1.0f);

                float Yaw = std::atan2(-DZ, DX);
                FVector3 Euler(0.0f, Yaw, 0.0f);
                DoorTransform.SetRotationFromEuler(Euler);

                DoorActor->SetTransform(DoorTransform);

                DoorState->DoorActor = DoorActor;

                Scene->AddActor(DoorActor);
            }
        }
    }

    DLevelCollision *Collision = new DLevelCollision(Geometry, 0.3f, Scene);
    Scene->SetLevel(Geometry, Collision);

    DSimplePhysicsWorld *PhysicsWorld = new DSimplePhysicsWorld(Geometry, 0.3f, Scene);
    Scene->SetPhysicsWorld(PhysicsWorld);

    if (Camera != 0)
    {
        Camera->SetPosition(FVector3(PlayerPosition.X, PlayerPosition.Y + 0.5f, PlayerPosition.Z));
    }

    const DPhysicsWorld *ScenePhysics = Scene->GetPhysicsWorld();

    APlayer *Player = new APlayer(Input, Camera, ScenePhysics, Scene);
    FTransform PlayerTransform;
    PlayerTransform.Position = PlayerPosition;
    Player->SetTransform(PlayerTransform);

    Scene->AddActor(Player);
    Scene->SetPlayer(Player);

    return Scene;
}

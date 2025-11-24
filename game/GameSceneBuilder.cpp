#include "GameSceneBuilder.h"

#include "graphics/Camera.h"
#include "graphics/Mesh.h"
#include "graphics/ShaderProgram.h"
#include "graphics/Texture.h"
#include "physics/SimplePhysicsWorld.h"
#include "level/LevelGeometry.h"
#include "resource/ResourceManager.h"
#include "actors/CeilingActor.h"
#include "actors/Enemy.h"
#include "actors/FloorActor.h"
#include "actors/DoorActor.h"
#include "actors/KeyActor.h"
#include "actors/Player.h"
#include "actors/WallActor.h"
#include "window/Input.h"
#include "GameScene.h"

namespace
{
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

    // Build simple geometry: for each sector, create a single floor/ceiling box
    for (size_t SectorIndex = 0; SectorIndex < Sectors.size(); ++SectorIndex)
    {
        const FLevelSector &Sector = Sectors[SectorIndex];

        float MinX = 0.0f;
        float MaxX = 0.0f;
        float MinY = 0.0f;
        float MaxY = 0.0f;
        bool bHasBounds = false;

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

            if (!bHasBounds)
            {
                MinX = X1;
                MaxX = X1;
                MinY = Y1;
                MaxY = Y1;
                bHasBounds = true;
            }

            if (X1 < MinX) MinX = X1;
            if (X1 > MaxX) MaxX = X1;
            if (Y1 < MinY) MinY = Y1;
            if (Y1 > MaxY) MaxY = Y1;

            if (X2 < MinX) MinX = X2;
            if (X2 > MaxX) MaxX = X2;
            if (Y2 < MinY) MinY = Y2;
            if (Y2 > MaxY) MaxY = Y2;
        }

        if (!bHasBounds)
        {
            continue;
        }

        float CenterX = 0.5f * (MinX + MaxX);
        float CenterZ = 0.5f * (MinY + MaxY);
        float Width = MaxX - MinX;
        float Depth = MaxY - MinY;

        if (SectorIndex < SectorCenters.size())
        {
            SectorCenters[SectorIndex] = FVector3(CenterX, 0.0f, CenterZ);
        }

        std::string FloorTexPath = "textures/" + Sector.FloorTexture;
        std::string CeilTexPath = "textures/" + Sector.CeilingTexture;

        DTexture *FloorTexture = Resources->LoadTexture(FloorTexPath);
        DTexture *CeilingTexture = Resources->LoadTexture(CeilTexPath);

        if (FloorTexture != 0)
        {
            AFloorActor *Floor = new AFloorActor(QuadMesh, FloorTexture, Shader);
            FTransform FloorTransform;
            FloorTransform.Position = FVector3(CenterX, Sector.FloorHeight, CenterZ);
            FloorTransform.Scale = FVector3(Width, Depth, 1);
            float Pitch = -3.1415926535f * 0.5f;
            FVector3 Euler(Pitch, 0.0f, 0.0f);
            FloorTransform.SetRotationFromEuler(Euler);
            Floor->SetTransform(FloorTransform);
            Scene->AddActor(Floor);
        }

        if (CeilingTexture != 0)
        {
            ACeilingActor *Ceiling = new ACeilingActor(QuadMesh, CeilingTexture, Shader);
            FTransform CeilingTransform;
            CeilingTransform.Position = FVector3(CenterX, Sector.CeilingHeight, CenterZ);
            CeilingTransform.Scale = FVector3(Width, Depth, 1);
            float Pitch = 3.1415926535f * 0.5f;
            FVector3 Euler(Pitch, 0.0f, 0.0f);
            CeilingTransform.SetRotationFromEuler(Euler);
            Ceiling->SetTransform(CeilingTransform);
            Scene->AddActor(Ceiling);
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

    // Simple walls from linedefs (add solid walls, portals, and doors)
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

                float Yaw = std::atan2(DZ, DX);
                FVector3 Euler(0.0f, Yaw, 0.0f);
                DoorTransform.SetRotationFromEuler(Euler);

                DoorActor->SetTransform(DoorTransform);

                DoorState->DoorActor = DoorActor;

                Scene->AddActor(DoorActor);
            }

            continue;
        }
        // Solid wall when there is no back sector
        if (LineDef.BackSector < 0)
        {
            float CenterY = 0.5f * (FrontSector.FloorHeight + FrontSector.CeilingHeight);
            float Height = FrontSector.CeilingHeight - FrontSector.FloorHeight;

            std::string WallTexPath = "textures/" + FrontSector.WallTexture;
            DTexture *WallTexture = Resources->LoadTexture(WallTexPath);

            if (WallTexture != 0)
            {
                AWallActor *WallActor = new AWallActor(QuadMesh, WallTexture, Shader);
                FTransform WallTransform;
                WallTransform.Position = FVector3(CenterX, CenterY, CenterZ);
                WallTransform.Scale = FVector3(Length, Height, 1.0f);

                float Yaw = std::atan2(DZ, DX);
                FVector3 Euler(0.0f, Yaw, 0.0f);
                WallTransform.SetRotationFromEuler(Euler);

                WallActor->SetTransform(WallTransform);
                Scene->AddActor(WallActor);
            }
        }
        else
        {
            // Portal between sectors: add upper and lower walls when heights differ
            if (LineDef.BackSector >= 0 && LineDef.BackSector < static_cast<int>(Sectors.size()))
            {
                const FLevelSector &BackSector = Sectors[static_cast<size_t>(LineDef.BackSector)];

                float FrontCeil = FrontSector.CeilingHeight;
                float BackCeil = BackSector.CeilingHeight;

                float UpperTop = FrontCeil > BackCeil ? FrontCeil : BackCeil;
                float UpperBottom = FrontCeil > BackCeil ? BackCeil : FrontCeil;

                if (UpperTop > UpperBottom + 0.001f)
                {
                    float CenterY = 0.5f * (UpperTop + UpperBottom);
                    float Height = UpperTop - UpperBottom;

                    const FLevelSector &HighSector = (FrontCeil > BackCeil) ? FrontSector : BackSector;
                    std::string WallTexPath = "textures/" + HighSector.WallTexture;
                    DTexture *WallTexture = Resources->LoadTexture(WallTexPath);

                    if (WallTexture != 0)
                    {
                        AWallActor *WallActor = new AWallActor(QuadMesh, WallTexture, Shader);
                        FTransform WallTransform;
                        WallTransform.Position = FVector3(CenterX, CenterY, CenterZ);
                        WallTransform.Scale = FVector3(Length, Height, 1.0f);

                        float Yaw = std::atan2(DZ, DX);
                        FVector3 Euler(0.0f, Yaw, 0.0f);
                        WallTransform.SetRotationFromEuler(Euler);

                        WallActor->SetTransform(WallTransform);
                        Scene->AddActor(WallActor);
                    }
                }

                float FrontFloor = FrontSector.FloorHeight;
                float BackFloor = BackSector.FloorHeight;

                float LowerTop = FrontFloor < BackFloor ? BackFloor : FrontFloor;
                float LowerBottom = FrontFloor < BackFloor ? FrontFloor : BackFloor;

                float LowerHeight = LowerTop - LowerBottom;

                if (LowerHeight > 0.001f)
                {
                    float CenterY = 0.5f * (LowerTop + LowerBottom);
                    float Height = LowerHeight;

                    const FLevelSector &LowSector = (FrontFloor < BackFloor) ? FrontSector : BackSector;
                    std::string WallTexPath = "textures/" + LowSector.WallTexture;
                    DTexture *WallTexture = Resources->LoadTexture(WallTexPath);

                    if (WallTexture != 0)
                    {
                        AWallActor *WallActor = new AWallActor(QuadMesh, WallTexture, Shader);
                        FTransform WallTransform;
                        WallTransform.Position = FVector3(CenterX, CenterY, CenterZ);
                        WallTransform.Scale = FVector3(Length, Height, 1.0f);

                        float Yaw = std::atan2(DZ, DX);
                        FVector3 Euler(0.0f, Yaw, 0.0f);
                        WallTransform.SetRotationFromEuler(Euler);

                        WallActor->SetTransform(WallTransform);
                        Scene->AddActor(WallActor);
                    }
                }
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

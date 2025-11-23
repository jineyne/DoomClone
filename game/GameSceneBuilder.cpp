#include "GameSceneBuilder.h"

#include "graphics/Camera.h"
#include "graphics/Mesh.h"
#include "graphics/ShaderProgram.h"
#include "graphics/Texture.h"
#include "level/LevelCollision.h"
#include "level/LevelMap.h"
#include "resource/ResourceManager.h"
#include "actors/CeilingActor.h"
#include "actors/Enemy.h"
#include "actors/FloorActor.h"
#include "actors/Player.h"
#include "scene/Scene.h"
#include "actors/WallActor.h"
#include "window/Input.h"

namespace
{
    const char *GetBasicVertexShaderSource()
    {
        return
            "#version 330 core\n"
            "layout(location = 0) in vec3 aPosition;\n"
            "layout(location = 1) in vec3 aNormal;\n"
            "layout(location = 2) in vec2 aTexCoord;\n"
            "uniform mat4 u_MVP;\n"
            "out vec2 vTexCoord;\n"
            "void main()\n"
            "{\n"
            "    vTexCoord = aTexCoord;\n"
            "    gl_Position = u_MVP * vec4(aPosition, 1.0);\n"
            "}\n";
    }

    const char *GetBasicFragmentShaderSource()
    {
        return
            "#version 330 core\n"
            "in vec2 vTexCoord;\n"
            "out vec4 FragColor;\n"
            "uniform sampler2D u_Texture;\n"
            "void main()\n"
            "{\n"
            "    FragColor = texture(u_Texture, vTexCoord);\n"
            "}\n";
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
}

DScene *CreateGameScene(DRenderer *Renderer, DResourceManager *Resources, DCamera *Camera, DInput *Input)
{
    (void)Renderer;

    DShaderProgram *Shader = Resources->CreateShaderFromSource("basic", GetBasicVertexShaderSource(), GetBasicFragmentShaderSource());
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

    DTexture *Texture = Resources->LoadTexture("textures/wall.jpg");
    if (Texture == 0)
    {
        return 0;
    }

    DLevelMap *LevelMap = new DLevelMap();
    std::string LevelPath;
    if (!Resources->GetAssetFullPath("levels/test_level.txt", LevelPath))
    {
        delete LevelMap;
        return 0;
    }

    if (!LevelMap->LoadFromFile(LevelPath.c_str()))
    {
        delete LevelMap;
        return 0;
    }

    DScene *Scene = new DScene();

    const float TileSize = 1.0f;
    const float WallHeight = 2.0f;
    const float LayerHeight = WallHeight;
    int LayerCount = LevelMap->GetLayerCount();
    for (int LayerIndex = 0; LayerIndex < LayerCount; ++LayerIndex)
    {
        const FLevelLayer *Layer = LevelMap->GetLayer(LayerIndex);
        if (Layer == 0)
        {
            continue;
        }

        float BaseY = static_cast<float>(LayerIndex) * LayerHeight;

        for (int Y = 0; Y < Layer->Height; ++Y)
        {
            for (int X = 0; X < Layer->Width; ++X)
            {
                const FLevelTile &Tile = Layer->GetTile(X, Y);

                float WorldX = static_cast<float>(X) * TileSize;
                float WorldZ = static_cast<float>(Y) * TileSize;

                // Floor
                {
                    AFloorActor *Floor = new AFloorActor(CubeMesh, Texture, Shader);
                    FTransform FloorTransform;
                    FloorTransform.Position = FVector3(WorldX, BaseY, WorldZ);
                    FloorTransform.Scale = FVector3(1.0f, 0.1f, 1.0f);
                    Floor->SetTransform(FloorTransform);
                    Scene->AddActor(Floor);
                }

                // Ceiling
                {
                    float CeilingHeight = BaseY + WallHeight;
                    ACeilingActor *Ceiling = new ACeilingActor(CubeMesh, Texture, Shader);
                    FTransform CeilingTransform;
                    CeilingTransform.Position = FVector3(WorldX, CeilingHeight, WorldZ);
                    CeilingTransform.Scale = FVector3(1.0f, 0.1f, 1.0f);
                    Ceiling->SetTransform(CeilingTransform);
                    Scene->AddActor(Ceiling);
                }

                if (!Tile.bSolid)
                {
                    if (Tile.Symbol == 'M')
                    {
                        float EnemyY = BaseY;
                        AEnemy *Enemy = new AEnemy(RegisteredEnemyMesh, Texture, Shader);
                        FTransform EnemyTransform;
                        EnemyTransform.Position = FVector3(WorldX, EnemyY, WorldZ);
                        Enemy->SetTransform(EnemyTransform);
                        Scene->AddActor(Enemy);
                    }
                    continue;
                }

                float SegmentHeight = WallHeight;
                if (Tile.Symbol == 'p')
                {
                    SegmentHeight = WallHeight * 0.5f;
                }
                else if (Tile.Symbol == 'P')
                {
                    SegmentHeight = WallHeight * 1.5f;
                }

                float WorldY = BaseY + SegmentHeight * 0.5f;

                AWallActor *WallActor = new AWallActor(CubeMesh, Texture, Shader);
                FTransform Transform;
                Transform.Position = FVector3(WorldX, WorldY, WorldZ);
                Transform.Scale = FVector3(1.0f, SegmentHeight, 1.0f);
                WallActor->SetTransform(Transform);

                Scene->AddActor(WallActor);
            }
        }
    }

    DLevelCollision *LevelCollision = new DLevelCollision(LevelMap, TileSize, 0.3f);

    FVector3 PlayerPosition(0.0f, 0.0f, 0.0f);
    if (LevelMap->HasPlayerSpawn())
    {
        int SpawnLayer = LevelMap->GetPlayerLayer();
        int SpawnTileX = LevelMap->GetPlayerTileX();
        int SpawnTileY = LevelMap->GetPlayerTileY();

        PlayerPosition.X = static_cast<float>(SpawnTileX) * TileSize;
        PlayerPosition.Y = static_cast<float>(SpawnLayer) * LayerHeight;
        PlayerPosition.Z = static_cast<float>(SpawnTileY) * TileSize;
    }

    if (Camera != 0)
    {
        Camera->SetPosition(FVector3(PlayerPosition.X, PlayerPosition.Y + 0.5f, PlayerPosition.Z));
    }

    APlayer *Player = new APlayer(Input, Camera, LevelCollision);
    FTransform PlayerTransform;
    PlayerTransform.Position = PlayerPosition;
    Player->SetTransform(PlayerTransform);

    Scene->AddActor(Player);

    return Scene;
}

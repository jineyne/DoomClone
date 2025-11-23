#include "core/Application.h"

#include <GLFW/glfw3.h>

#include "core/Log.h"
#include "core/Time.h"
#include "graphics/Camera.h"
#include "graphics/Mesh.h"
#include "graphics/ShaderProgram.h"
#include "graphics/Texture.h"
#include "graphics/GLContext.h"
#include "graphics/Renderer.h"
#include "level/LevelCollision.h"
#include "resource/ResourceManager.h"
#include "scene/CubeActor.h"
#include "scene/Player.h"
#include "scene/WallActor.h"
#include "scene/FloorActor.h"
#include "scene/CeilingActor.h"
#include "scene/Enemy.h"
#include "scene/Scene.h"
#include "scene/SceneManager.h"
#include "level/LevelMap.h"
#include "math/Matrix.h"
#include "math/Vector.h"
#include "scene/CeilingActor.h"
#include "scene/FloorActor.h"
#include "window/Window.h"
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

DApplication::DApplication()
    : bIsRunning(false)
    , Time(0)
    , Window(0)
    , Input(0)
    , GraphicsContext(0)
    , Camera(0)
    , Shader(0)
    , Mesh(0)
    , Texture(0)
    , Renderer(0)
    , SceneManager(0)
    , ResourceManager(0)
    , LevelMap(0)
    , LevelCollision(0)
{
}

DApplication::~DApplication()
{
    Shutdown();
}

int DApplication::Run()
{
    DLog::Initialize();

    if (!Initialize())
    {
        DLog::Info("Application initialization failed.");
        DLog::Shutdown();
        return -1;
    }

    MainLoop();

    DLog::Shutdown();

    return 0;
}

bool DApplication::Initialize()
{
    DLog::Info("Application initializing...");

    Window = new DWindow();
    if (!Window->Initialize(1280, 720, "DoomClone"))
    {
        DLog::Info("Failed to create window.");
        return false;
    }

    Time = new DTime();
    Time->Initialize();

    Input = new DInput();
    Input->Initialize(Window);

    GraphicsContext = new DGLContext();
    if (!GraphicsContext->Initialize(Window))
    {
        DLog::Info("Failed to initialize graphics context.");
        return false;
    }

    Renderer = new DRenderer();

    ResourceManager = new DResourceManager();
    if (!ResourceManager->Initialize())
    {
        DLog::Info("Failed to initialize resource manager.");
        return false;
    }

    Shader = ResourceManager->CreateShaderFromSource("basic", GetBasicVertexShaderSource(), GetBasicFragmentShaderSource());
    if (Shader == 0)
    {
        DLog::Info("Failed to initialize shader program.");
        return false;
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
        DLog::Info("Failed to initialize mesh.");
        return false;
    }

    Mesh = ResourceManager->RegisterMesh("cube", CubeMesh);

    float *EnemyVertices = 0;
    int EnemyVertexCount = 0;
    unsigned int *EnemyIndices = 0;
    int EnemyIndexCount = 0;
    BuildEnemyPlaneData(EnemyVertices, EnemyVertexCount, EnemyIndices, EnemyIndexCount);

    DMesh *EnemyMesh = new DMesh();
    if (!EnemyMesh->Initialize(EnemyVertices, EnemyVertexCount, EnemyIndices, EnemyIndexCount))
    {
        delete EnemyMesh;
        DLog::Info("Failed to initialize enemy mesh.");
        return false;
    }

    DMesh *RegisteredEnemyMesh = ResourceManager->RegisterMesh("enemy_plane", EnemyMesh);

    Texture = ResourceManager->LoadTexture("textures/wall.jpg");
    if (Texture == 0)
    {
        DLog::Info("Failed to load texture. Continuing without texture file (ensure game/assets/textures/cube.bmp exists and is 24-bit BMP).");
    }

    Camera = new DCamera();
    float Aspect = static_cast<float>(Window->GetWidth()) / static_cast<float>(Window->GetHeight());
    Camera->SetPerspective(45.0f, Aspect, 0.1f, 100.0f);

    LevelMap = new DLevelMap();
    std::string LevelPath;
    if (!ResourceManager->GetAssetFullPath("levels/test_level.txt", LevelPath))
    {
        DLog::Info("Failed to resolve level path.");
        return false;
    }

    if (!LevelMap->LoadFromFile(LevelPath.c_str()))
    {
        DLog::Info("Failed to load level file.");
        return false;
    }

    SceneManager = new DSceneManager();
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
                    AFloorActor *Floor = new AFloorActor(Mesh, Texture, Shader);
                    FTransform FloorTransform;
                    FloorTransform.Position = FVector3(WorldX, BaseY, WorldZ);
                    FloorTransform.Scale = FVector3(1.0f, 0.1f, 1.0f);
                    Floor->SetTransform(FloorTransform);
                    Scene->AddActor(Floor);
                }

                // Ceiling
                {
                    float CeilingHeight = BaseY + WallHeight;
                    ACeilingActor *Ceiling = new ACeilingActor(Mesh, Texture, Shader);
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

                AWallActor *WallActor = new AWallActor(Mesh, Texture, Shader);
                FTransform Transform;
                Transform.Position = FVector3(WorldX, WorldY, WorldZ);
                Transform.Scale = FVector3(1.0f, SegmentHeight, 1.0f);
                WallActor->SetTransform(Transform);

                Scene->AddActor(WallActor);
            }
        }
    }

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

    Camera->SetPosition(FVector3(PlayerPosition.X, PlayerPosition.Y + 0.5f, PlayerPosition.Z));

    LevelCollision = new DLevelCollision(LevelMap, TileSize, 0.3f);

    APlayer *Player = new APlayer(Input, Camera, LevelCollision);
    FTransform PlayerTransform;
    PlayerTransform.Position = PlayerPosition;
    Player->SetTransform(PlayerTransform);

    Scene->AddActor(Player);

    SceneManager->SetCurrentScene(Scene);

    bIsRunning = true;

    DLog::Info("Application initialized.");

    return true;
}

void DApplication::Shutdown()
{
    if (LevelCollision != 0)
    {
        delete LevelCollision;
        LevelCollision = 0;
    }

    if (LevelMap != 0)
    {
        delete LevelMap;
        LevelMap = 0;
    }

    if (Camera != 0)
    {
        delete Camera;
        Camera = 0;
    }

    if (Renderer != 0)
    {
        delete Renderer;
        Renderer = 0;
    }

    if (SceneManager != 0)
    {
        delete SceneManager;
        SceneManager = 0;
    }

    if (ResourceManager != 0)
    {
        delete ResourceManager;
        ResourceManager = 0;
    }

    if (Input != 0)
    {
        delete Input;
        Input = 0;
    }

    if (Time != 0)
    {
        delete Time;
        Time = 0;
    }

    if (GraphicsContext != 0)
    {
        delete GraphicsContext;
        GraphicsContext = 0;
    }

    if (Window != 0)
    {
        delete Window;
        Window = 0;
    }

    bIsRunning = false;
}

void DApplication::MainLoop()
{
    while (bIsRunning && Window != 0 && !Window->ShouldClose())
    {
        Time->Tick();

        ProcessInput();
        Window->PollEvents();

        if (GraphicsContext != 0)
        {
            GraphicsContext->BeginFrame();
        }

        RenderScene();

        if (GraphicsContext != 0)
        {
            GraphicsContext->EndFrame();
        }
    }
}

void DApplication::ProcessInput()
{
    if (Input == 0)
    {
        return;
    }

    if (Input->IsKeyPressed(GLFW_KEY_ESCAPE))
    {
        bIsRunning = false;
    }
}

void DApplication::RenderScene()
{
    if (Renderer == 0 || Camera == 0 || SceneManager == 0)
    {
        return;
    }

    FMatrix4 View = Camera->GetViewMatrix();
    FMatrix4 Projection = Camera->GetProjectionMatrix();

    FMatrix4 ViewProjection = Projection * View;

    Renderer->SetViewProjection(ViewProjection);

    double DeltaTime = 0.0;
    if (Time != 0)
    {
        DeltaTime = Time->GetDeltaTime();
    }

    DScene *Scene = SceneManager->GetCurrentScene();
    if (Scene == 0)
    {
        return;
    }

    Scene->UpdateActors(DeltaTime);
    Scene->CollectRenderElements(Renderer);
    Renderer->RenderAll();
}

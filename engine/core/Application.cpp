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
#include "math/Matrix.h"
#include "math/Vector.h"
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
    , CubeRotationRadians(0.0f)
    , Renderer(0)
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

    GraphicsContext = new DGLContext();
    if (!GraphicsContext->Initialize(Window))
    {
        DLog::Info("Failed to initialize graphics context.");
        return false;
    }

    Renderer = new DRenderer();

    Shader = new DShaderProgram();
    if (!Shader->InitializeFromSource(GetBasicVertexShaderSource(), GetBasicFragmentShaderSource()))
    {
        DLog::Info("Failed to initialize shader program.");
        return false;
    }

    float *CubeVertices = 0;
    int CubeVertexCount = 0;
    unsigned int *CubeIndices = 0;
    int CubeIndexCount = 0;
    BuildCubeData(CubeVertices, CubeVertexCount, CubeIndices, CubeIndexCount);

    Mesh = new DMesh();
    if (!Mesh->Initialize(CubeVertices, CubeVertexCount, CubeIndices, CubeIndexCount))
    {
        DLog::Info("Failed to initialize mesh.");
        return false;
    }

    Texture = new DTexture();
    if (!Texture->LoadFromFile("D:/Projects/DoomClone/assets/textures/wall.jpg"))
    {
        DLog::Info("Failed to load texture. Continuing without texture file (ensure game/assets/textures/cube.bmp exists and is 24-bit BMP).");
    }

    Camera = new DCamera();
    Camera->SetPosition(FVector3(0.0f, 0.0f, 3.0f));
    float Aspect = static_cast<float>(Window->GetWidth()) / static_cast<float>(Window->GetHeight());
    Camera->SetPerspective(45.0f, Aspect, 0.1f, 100.0f);

    Time = new DTime();
    Time->Initialize();

    Input = new DInput();
    Input->Initialize(Window);

    bIsRunning = true;

    DLog::Info("Application initialized.");

    return true;
}

void DApplication::Shutdown()
{
    if (Texture != 0)
    {
        delete Texture;
        Texture = 0;
    }

    if (Mesh != 0)
    {
        delete Mesh;
        Mesh = 0;
    }

    if (Shader != 0)
    {
        delete Shader;
        Shader = 0;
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
    if (Renderer == 0 || Shader == 0 || Mesh == 0 || Camera == 0)
    {
        return;
    }

    double DeltaTime = 0.0;
    if (Time != 0)
    {
        DeltaTime = Time->GetDeltaTime();
    }

    CubeRotationRadians += static_cast<float>(DeltaTime) * 1.0f;

    FMatrix4 Model = FMatrix4::RotationY(CubeRotationRadians);
    FMatrix4 View = Camera->GetViewMatrix();
    FMatrix4 Projection = Camera->GetProjectionMatrix();

    FMatrix4 ViewProjection = Projection * View;

    Renderer->SetViewProjection(ViewProjection);

    FRenderElement Element;
    Element.Mesh = Mesh;
    Element.Texture = Texture;
    Element.Shader = Shader;
    Element.WorldMatrix = Model;
    Element.bDepthTest = true;
    Element.bTransparent = false;

    Renderer->Submit(Element);
    Renderer->RenderAll();
}

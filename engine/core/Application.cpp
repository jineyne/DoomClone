#include "core/Application.h"

#include <GLFW/glfw3.h>

#include "core/Log.h"
#include "core/Time.h"
#include "graphics/Camera.h"
#include "graphics/GLContext.h"
#include "graphics/Renderer.h"
#include "resource/ResourceManager.h"
#include "scene/Scene.h"
#include "scene/SceneManager.h"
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

}

DApplication::DApplication()
    : bIsRunning(false)
    , Time(0)
    , Window(0)
    , Input(0)
    , GraphicsContext(0)
    , Camera(0)
    , Renderer(0)
    , SceneManager(0)
    , ResourceManager(0)
    , SceneCreateCallback(0)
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

void DApplication::SetSceneCreateCallback(FSceneCreateCallback InCallback)
{
    SceneCreateCallback = InCallback;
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

    Camera = new DCamera();
    float Aspect = static_cast<float>(Window->GetWidth()) / static_cast<float>(Window->GetHeight());
    Camera->SetPerspective(45.0f, Aspect, 0.1f, 100.0f);

    SceneManager = new DSceneManager();

    if (SceneCreateCallback != 0)
    {
        DScene *Scene = SceneCreateCallback(Renderer, ResourceManager, Camera, Input);
        if (Scene != 0)
        {
            SceneManager->SetCurrentScene(Scene);
        }
        else
        {
            DLog::Info("Scene creation callback returned null scene.");
            return false;
        }
    }
    else
    {
        DLog::Info("Scene creation callback is not set.");
        return false;
    }

    bIsRunning = true;

    DLog::Info("Application initialized.");

    return true;
}

void DApplication::Shutdown()
{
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

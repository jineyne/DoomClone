#include "core/Application.h"

#include <GLFW/glfw3.h>

#include "core/Log.h"
#include "core/Time.h"
#include "core/ImGuiLayer.h"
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
    , ImGuiLayer(0)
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
    {
        FDirectionalLight DefaultLight;
        DefaultLight.Direction = FVector3(-0.3f, -1.0f, -0.4f);
        DefaultLight.Color = FVector3(1.0f, 1.0f, 1.0f);
        DefaultLight.Intensity = 1.2f;
        Renderer->SetDirectionalLight(DefaultLight);
        Renderer->SetShadowParameters(0.0005f, 1.2f);
        Renderer->SetShadowSlopeBias(0.0010f);
        Renderer->SetShadowsEnabled(true);
    }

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

    ImGuiLayer = new DImGuiLayer();
    ImGuiLayer->Initialize(Window, GraphicsContext);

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

    if (ImGuiLayer != 0)
    {
        ImGuiLayer->Shutdown();
        delete ImGuiLayer;
        ImGuiLayer = 0;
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

        if (ImGuiLayer != 0)
        {
            ImGuiLayer->BeginFrame();
        }

        if (GraphicsContext != 0)
        {
            GraphicsContext->BeginFrame();
        }

        RenderScene();

        if (ImGuiLayer != 0)
        {
            ImGuiLayer->EndFrame();
        }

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

    Renderer->SetCameraPosition(Camera->GetPosition());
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

    Scene->OnGui();
}

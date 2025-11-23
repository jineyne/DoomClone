#pragma once

class DWindow;
class DInput;
class DTime;
class DGLContext;
class DCamera;
class DRenderer;
class DSceneManager;
class DResourceManager;
class DScene;

typedef DScene *(*FSceneCreateCallback)(DRenderer *Renderer, DResourceManager *Resources, DCamera *Camera, DInput *Input);

class DApplication
{
private:
    bool bIsRunning;
    DTime *Time;
    DWindow *Window;
    DInput *Input;
    DGLContext *GraphicsContext;
    DCamera *Camera;
    DRenderer *Renderer;
    DSceneManager *SceneManager;
    DResourceManager *ResourceManager;
    FSceneCreateCallback SceneCreateCallback;

public:
    DApplication();
    ~DApplication();

public:
    int Run();
    void SetSceneCreateCallback(FSceneCreateCallback InCallback);

private:
    bool Initialize();
    void Shutdown();
    void MainLoop();
    void ProcessInput();
    void RenderScene();
};

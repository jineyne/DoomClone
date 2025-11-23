#pragma once

class DWindow;
class DInput;
class DTime;
class DGLContext;
class DCamera;
class DShaderProgram;
class DMesh;
class DTexture;
class DRenderer;
class DSceneManager;
class DResourceManager;
class DLevelMap;
class DLevelCollision;

class DApplication
{
private:
    bool bIsRunning;
    DTime *Time;
    DWindow *Window;
    DInput *Input;
    DGLContext *GraphicsContext;
    DCamera *Camera;
    DShaderProgram *Shader;
    DMesh *Mesh;
    DTexture *Texture;
    DRenderer *Renderer;
    DSceneManager *SceneManager;
    DResourceManager *ResourceManager;
    DLevelMap *LevelMap;
    DLevelCollision *LevelCollision;

public:
    DApplication();
    ~DApplication();

public:
    int Run();

private:
    bool Initialize();
    void Shutdown();
    void MainLoop();
    void ProcessInput();
    void RenderScene();
};

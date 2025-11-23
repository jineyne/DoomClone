#pragma once

class DWindow;
class DGLContext;

class DImGuiLayer
{
public:
    DImGuiLayer();
    ~DImGuiLayer();

public:
    bool Initialize(DWindow *InWindow, DGLContext *InContext);
    void Shutdown();

public:
    void BeginFrame();
    void EndFrame();
};


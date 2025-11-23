#pragma once

class DWindow;

class DGLContext
{
public:
    DGLContext();
    ~DGLContext();

public:
    bool Initialize(DWindow *InWindow);
    void SetViewport(int Width, int Height);

public:
    void BeginFrame();
    void EndFrame();

private:
    DWindow *Window;
};


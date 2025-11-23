#pragma once

struct GLFWwindow;

class DWindow
{
public:
    DWindow();
    ~DWindow();

public:
    bool Initialize(int InWidth, int InHeight, const char *InTitle);

public:
    void PollEvents();
    bool ShouldClose() const;

public:
    int GetWidth() const;
    int GetHeight() const;
    GLFWwindow *GetNativeHandle() const;

private:
    static bool InitializeGLFW();
    static void ShutdownGLFW();

private:
    GLFWwindow *WindowHandle;
    int Width;
    int Height;
};


#include "window/Window.h"

#include <GLFW/glfw3.h>

namespace
{
    int GLFWWindowCount = 0;
}

DWindow::DWindow()
    : WindowHandle(0)
    , Width(0)
    , Height(0)
{
}

DWindow::~DWindow()
{
    if (WindowHandle != 0)
    {
        glfwDestroyWindow(WindowHandle);
        WindowHandle = 0;

        --GLFWWindowCount;
        if (GLFWWindowCount == 0)
        {
            ShutdownGLFW();
        }
    }
}

bool DWindow::Initialize(int InWidth, int InHeight, const char *InTitle)
{
    if (!InitializeGLFW())
    {
        return false;
    }

    Width = InWidth;
    Height = InHeight;

    WindowHandle = glfwCreateWindow(Width, Height, InTitle, 0, 0);
    if (WindowHandle == 0)
    {
        return false;
    }

    ++GLFWWindowCount;

    glfwMakeContextCurrent(WindowHandle);

    return true;
}

void DWindow::PollEvents()
{
    glfwPollEvents();
}

bool DWindow::ShouldClose() const
{
    if (WindowHandle == 0)
    {
        return true;
    }

    return glfwWindowShouldClose(WindowHandle) != 0;
}

int DWindow::GetWidth() const
{
    return Width;
}

int DWindow::GetHeight() const
{
    return Height;
}

GLFWwindow *DWindow::GetNativeHandle() const
{
    return WindowHandle;
}

bool DWindow::InitializeGLFW()
{
    if (GLFWWindowCount == 0)
    {
        if (glfwInit() == 0)
        {
            return false;
        }
    }

    return true;
}

void DWindow::ShutdownGLFW()
{
    glfwTerminate();
}


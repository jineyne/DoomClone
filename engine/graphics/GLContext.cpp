#include "graphics/GLContext.h"
#include "window/Window.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

DGLContext::DGLContext()
    : Window(0)
{
}

DGLContext::~DGLContext()
{
}

bool DGLContext::Initialize(DWindow *InWindow)
{
    Window = InWindow;

    if (Window == 0 || Window->GetNativeHandle() == 0)
    {
        return false;
    }

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        return false;
    }

    glEnable(GL_DEPTH_TEST);

    int Width = Window->GetWidth();
    int Height = Window->GetHeight();
    SetViewport(Width, Height);

    return true;
}

void DGLContext::SetViewport(int Width, int Height)
{
    glViewport(0, 0, Width, Height);
}

void DGLContext::BeginFrame()
{
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void DGLContext::EndFrame()
{
    if (Window != 0 && Window->GetNativeHandle() != 0)
    {
        glfwSwapBuffers(Window->GetNativeHandle());
    }
}

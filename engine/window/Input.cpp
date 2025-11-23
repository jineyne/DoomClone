#include "window/Input.h"
#include "window/Window.h"

#include <GLFW/glfw3.h>

DInput::DInput()
    : Window(0)
{
}

DInput::~DInput()
{
}

void DInput::Initialize(DWindow *InWindow)
{
    Window = InWindow;
}

bool DInput::IsKeyPressed(int Key) const
{
    if (Window == 0 || Window->GetNativeHandle() == 0)
    {
        return false;
    }

    int State = glfwGetKey(Window->GetNativeHandle(), Key);
    return State == GLFW_PRESS || State == GLFW_REPEAT;
}


#include "window/Input.h"
#include "window/Window.h"

#include <GLFW/glfw3.h>

DInput::DInput()
    : Window(0)
    , LastMouseX(0.0)
    , LastMouseY(0.0)
    , bMouseInitialized(false)
{
}

DInput::~DInput()
{
}

void DInput::Initialize(DWindow *InWindow)
{
    Window = InWindow;

    if (Window != 0 && Window->GetNativeHandle() != 0)
    {
        double X = 0.0;
        double Y = 0.0;
        glfwGetCursorPos(Window->GetNativeHandle(), &X, &Y);
        LastMouseX = X;
        LastMouseY = Y;
        bMouseInitialized = true;

        glfwSetInputMode(Window->GetNativeHandle(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    }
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

void DInput::GetMouseDelta(double &OutDeltaX, double &OutDeltaY)
{
    OutDeltaX = 0.0;
    OutDeltaY = 0.0;

    if (Window == 0 || Window->GetNativeHandle() == 0)
    {
        return;
    }

    double CurrentX = 0.0;
    double CurrentY = 0.0;
    glfwGetCursorPos(Window->GetNativeHandle(), &CurrentX, &CurrentY);

    if (!bMouseInitialized)
    {
        LastMouseX = CurrentX;
        LastMouseY = CurrentY;
        bMouseInitialized = true;
        return;
    }

    OutDeltaX = CurrentX - LastMouseX;
    OutDeltaY = CurrentY - LastMouseY;

    LastMouseX = CurrentX;
    LastMouseY = CurrentY;
}

bool DInput::IsMouseButtonPressed(int Button) const
{
    if (Window == 0 || Window->GetNativeHandle() == 0)
    {
        return false;
    }

    int State = glfwGetMouseButton(Window->GetNativeHandle(), Button);
    return State == GLFW_PRESS;
}

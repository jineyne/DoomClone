#include "core/ImGuiLayer.h"

#include "graphics/GLContext.h"
#include "window/Window.h"

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>

DImGuiLayer::DImGuiLayer()
{
}

DImGuiLayer::~DImGuiLayer()
{
}

bool DImGuiLayer::Initialize(DWindow *InWindow, DGLContext *InContext)
{
    (void)InContext;

    if (InWindow == 0 || InWindow->GetNativeHandle() == 0)
    {
        return false;
    }

    GLFWwindow *WindowHandle = InWindow->GetNativeHandle();

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(WindowHandle, true);
    ImGui_ImplOpenGL3_Init("#version 460");

    return true;
}

void DImGuiLayer::Shutdown()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void DImGuiLayer::BeginFrame()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void DImGuiLayer::EndFrame()
{
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

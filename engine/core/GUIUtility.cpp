#include "core/GUIUtility.h"

#include <cstdio>

#include "imgui.h"

void DGUIUtility::BeginHudWindow(const char *Name, float X, float Y)
{
    ImGui::SetNextWindowBgAlpha(0.0f);
    ImGui::Begin(Name,
                 0,
                 ImGuiWindowFlags_NoTitleBar |
                 ImGuiWindowFlags_NoResize |
                 ImGuiWindowFlags_NoMove |
                 ImGuiWindowFlags_NoSavedSettings |
                 ImGuiWindowFlags_AlwaysAutoResize);
    ImGui::SetWindowPos(ImVec2(X, Y), ImGuiCond_Always);
}

void DGUIUtility::EndHudWindow()
{
    ImGui::End();
}

void DGUIUtility::Text(const char *Format, ...)
{
    char Buffer[512];

    va_list Args;
    va_start(Args, Format);
    vsnprintf(Buffer, sizeof(Buffer), Format, Args);
    va_end(Args);

    Buffer[sizeof(Buffer) - 1] = '\0';

    ImGui::TextUnformatted(Buffer);
}


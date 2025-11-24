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

double DGUIUtility::GetTime()
{
    return ImGui::GetTime();
}

void DGUIUtility::GetDisplaySize(float &OutWidth, float &OutHeight)
{
    ImGuiIO &IO = ImGui::GetIO();
    OutWidth = IO.DisplaySize.x;
    OutHeight = IO.DisplaySize.y;
}

void DGUIUtility::CalculateTextSize(const char *Text, float &OutWidth, float &OutHeight)
{
    if (Text == 0)
    {
        OutWidth = 0.0f;
        OutHeight = 0.0f;
        return;
    }

    ImVec2 Size = ImGui::CalcTextSize(Text);
    OutWidth = Size.x;
    OutHeight = Size.y;
}

void DGUIUtility::SetWindowFontScale(float Scale)
{
    ImGui::SetWindowFontScale(Scale);
}

void DGUIUtility::ProgressBar(float Fraction, float Width, float Height)
{
    if (Width <= 0.0f || Height <= 0.0f)
    {
        return;
    }

    if (Fraction < 0.0f)
    {
        Fraction = 0.0f;
    }
    if (Fraction > 1.0f)
    {
        Fraction = 1.0f;
    }

    ImVec2 Size(Width, Height);
    ImGui::ProgressBar(Fraction, Size, "");
}

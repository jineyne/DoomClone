#pragma once

#include <cstdarg>

class DGUIUtility
{
public:
    static void BeginHudWindow(const char *Name, float X, float Y);
    static void EndHudWindow();
    static void Text(const char *Format, ...);

public:
    // Thin ImGui API wrappers for game/UI code
    static double GetTime();
    static void GetDisplaySize(float &OutWidth, float &OutHeight);
    static void CalculateTextSize(const char *Text, float &OutWidth, float &OutHeight);
    static void SetWindowFontScale(float Scale);
    static void ProgressBar(float Fraction, float Width, float Height);
};

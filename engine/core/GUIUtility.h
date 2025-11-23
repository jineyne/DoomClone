#pragma once

#include <cstdarg>

class DGUIUtility
{
public:
    static void BeginHudWindow(const char *Name, float X, float Y);
    static void EndHudWindow();
    static void Text(const char *Format, ...);
};


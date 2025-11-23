#include "core/Log.h"

#include <iostream>

void DLog::Initialize()
{
    std::cout << "[Log] Initialized." << std::endl;
}

void DLog::Shutdown()
{
    std::cout << "[Log] Shutdown." << std::endl;
}

void DLog::Info(const char *Message)
{
    std::cout << "[Info] " << Message << std::endl;
}


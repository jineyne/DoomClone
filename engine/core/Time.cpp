#include "core/Time.h"

#include <chrono>

namespace
{
    double GetCurrentTimeSeconds()
    {
        typedef std::chrono::high_resolution_clock Clock;
        Clock::time_point Now = Clock::now();
        std::chrono::duration<double> Duration = Now.time_since_epoch();
        return Duration.count();
    }
}

DTime::DTime()
    : LastFrameTime(0.0)
    , DeltaTime(0.0)
    , AccumulatedTime(0.0)
    , FrameCount(0)
    , CurrentFPS(0.0)
{
}

void DTime::Initialize()
{
    LastFrameTime = GetCurrentTimeSeconds();
    DeltaTime = 0.0;
    AccumulatedTime = 0.0;
    FrameCount = 0;
    CurrentFPS = 0.0;
}

void DTime::Tick()
{
    double CurrentTime = GetCurrentTimeSeconds();
    DeltaTime = CurrentTime - LastFrameTime;
    LastFrameTime = CurrentTime;

    AccumulatedTime += DeltaTime;
    ++FrameCount;

    if (AccumulatedTime >= 1.0)
    {
        CurrentFPS = static_cast<double>(FrameCount) / AccumulatedTime;
        AccumulatedTime = 0.0;
        FrameCount = 0;
    }
}

double DTime::GetDeltaTime() const
{
    return DeltaTime;
}

double DTime::GetFPS() const
{
    return CurrentFPS;
}


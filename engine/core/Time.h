#pragma once

class DTime
{
public:
    DTime();

public:
    void Initialize();
    void Tick();

public:
    double GetDeltaTime() const;
    double GetFPS() const;

private:
    double LastFrameTime;
    double DeltaTime;

    double AccumulatedTime;
    int FrameCount;
    double CurrentFPS;
};


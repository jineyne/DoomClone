#pragma once

class DWindow;

class DInput
{
private:
    DWindow *Window;
    double LastMouseX;
    double LastMouseY;
    bool bMouseInitialized;

public:
    DInput();
    ~DInput();

public:
    void Initialize(DWindow *InWindow);

public:
    bool IsKeyPressed(int Key) const;
    void GetMouseDelta(double &OutDeltaX, double &OutDeltaY);
    bool IsMouseButtonPressed(int Button) const;
};

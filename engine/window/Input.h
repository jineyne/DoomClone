#pragma once

class DWindow;

class DInput
{
public:
    DInput();
    ~DInput();

public:
    void Initialize(DWindow *InWindow);

public:
    bool IsKeyPressed(int Key) const;

private:
    DWindow *Window;
};


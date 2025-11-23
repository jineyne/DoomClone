#pragma once

class DScene;

class DSceneManager
{
private:
    DScene *CurrentScene;

public:
    DSceneManager();
    ~DSceneManager();

public:
    void SetCurrentScene(DScene *Scene);
    DScene *GetCurrentScene() const;
};

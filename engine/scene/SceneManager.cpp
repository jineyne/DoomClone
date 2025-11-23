#include "scene/SceneManager.h"

#include "scene/Scene.h"

DSceneManager::DSceneManager()
    : CurrentScene(0)
{
}

DSceneManager::~DSceneManager()
{
    if (CurrentScene != 0)
    {
        delete CurrentScene;
        CurrentScene = 0;
    }
}

void DSceneManager::SetCurrentScene(DScene *Scene)
{
    if (CurrentScene != 0)
    {
        delete CurrentScene;
        CurrentScene = 0;
    }

    CurrentScene = Scene;
}

DScene *DSceneManager::GetCurrentScene() const
{
    return CurrentScene;
}


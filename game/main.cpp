#include "core/Application.h"

#include "GameSceneBuilder.h"

int main()
{
    DApplication Application;
    Application.SetSceneCreateCallback(&CreateGameScene);
    return Application.Run();
}

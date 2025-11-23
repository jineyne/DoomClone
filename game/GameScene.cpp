#include "GameScene.h"

#include "level/LevelCollision.h"
#include "level/LevelMap.h"

DGameScene::DGameScene()
    : DScene()
    , LevelMap(0)
    , LevelCollision(0)
{
}

DGameScene::~DGameScene()
{
    if (LevelCollision != 0)
    {
        delete LevelCollision;
        LevelCollision = 0;
    }

    if (LevelMap != 0)
    {
        delete LevelMap;
        LevelMap = 0;
    }
}

void DGameScene::SetLevel(DLevelMap *InLevelMap, DLevelCollision *InLevelCollision)
{
    LevelMap = InLevelMap;
    LevelCollision = InLevelCollision;
}

const DLevelMap *DGameScene::GetLevelMap() const
{
    return LevelMap;
}

const DLevelCollision *DGameScene::GetLevelCollision() const
{
    return LevelCollision;
}


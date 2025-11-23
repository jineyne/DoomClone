#pragma once

#include "scene/Scene.h"

class DLevelMap;
class DLevelCollision;

class DGameScene : public DScene
{
private:
    DLevelMap *LevelMap;
    DLevelCollision *LevelCollision;

public:
    DGameScene();
    virtual ~DGameScene();

public:
    void SetLevel(DLevelMap *InLevelMap, DLevelCollision *InLevelCollision);
    const DLevelMap *GetLevelMap() const;
    const DLevelCollision *GetLevelCollision() const;
};


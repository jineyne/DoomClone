#pragma once

#include "scene/Scene.h"

#include <vector>

class DLevelMap;
class DLevelCollision;
class APlayer;
class AEnemy;
struct FVector3;

class DGameScene : public DScene
{
private:
    DLevelMap *LevelMap;
    DLevelCollision *LevelCollision;
    APlayer *Player;
    float TileSize;
    std::vector<AEnemy *> Enemies;

public:
    DGameScene();
    virtual ~DGameScene();

public:
    void SetLevel(DLevelMap *InLevelMap, DLevelCollision *InLevelCollision, float InTileSize);
    void SetPlayer(APlayer *InPlayer);
    void AddEnemy(AEnemy *InEnemy);

    void ApplyHitscanDamage(const FVector3 &Origin, const FVector3 &Direction, float MaxDistance, float DamageAmount);

    const DLevelMap *GetLevelMap() const;
    const DLevelCollision *GetLevelCollision() const;
    const APlayer *GetPlayer() const;
    float GetTileSize() const;
};

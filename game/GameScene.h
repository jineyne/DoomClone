#pragma once

#include "scene/Scene.h"

#include <vector>

class DLevelGeometry;
class DLevelCollision;
class APlayer;
class AEnemy;
struct FVector3;

class DGameScene : public DScene
{
private:
    DLevelGeometry *Geometry;
    DLevelCollision *LevelCollision;
    APlayer *Player;
    std::vector<AEnemy *> Enemies;

public:
    DGameScene();
    virtual ~DGameScene();

public:
    void SetLevel(DLevelGeometry *InGeometry, DLevelCollision *InLevelCollision);
    void SetPlayer(APlayer *InPlayer);
    void AddEnemy(AEnemy *InEnemy);

    void ApplyHitscanDamage(const FVector3 &Origin, const FVector3 &Direction, float MaxDistance, float DamageAmount);

    const DLevelGeometry *GetLevelMap() const;
    const DLevelCollision *GetLevelCollision() const;
    const APlayer *GetPlayer() const;
};

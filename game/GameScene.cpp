#include "GameScene.h"

#include "actors/Enemy.h"
#include "level/LevelCollision.h"
#include "level/LevelMap.h"
#include "actors/Player.h"

DGameScene::DGameScene()
    : DScene()
    , LevelMap(0)
    , LevelCollision(0)
    , Player(0)
    , TileSize(1.0f)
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

void DGameScene::SetLevel(DLevelMap *InLevelMap, DLevelCollision *InLevelCollision, float InTileSize)
{
    LevelMap = InLevelMap;
    LevelCollision = InLevelCollision;
    TileSize = InTileSize;
}

const DLevelMap *DGameScene::GetLevelMap() const
{
    return LevelMap;
}

const DLevelCollision *DGameScene::GetLevelCollision() const
{
    return LevelCollision;
}

void DGameScene::SetPlayer(APlayer *InPlayer)
{
    Player = InPlayer;
}

void DGameScene::AddEnemy(AEnemy *InEnemy)
{
    if (InEnemy == 0)
    {
        return;
    }

    Enemies.push_back(InEnemy);
}

void DGameScene::ApplyHitscanDamage(const FVector3 &Origin, const FVector3 &Direction, float MaxDistance, float DamageAmount)
{
    if (MaxDistance <= 0.0f || DamageAmount <= 0.0f)
    {
        return;
    }

    float ClosestT = MaxDistance;
    AEnemy *ClosestEnemy = 0;

    for (size_t Index = 0; Index < Enemies.size(); ++Index)
    {
        AEnemy *Enemy = Enemies[Index];
        if (Enemy == 0)
        {
            continue;
        }

        const FVector3 &EnemyPosition = Enemy->GetTransform().Position;

        FVector3 ToEnemy(
            EnemyPosition.X - Origin.X,
            EnemyPosition.Y - Origin.Y,
            EnemyPosition.Z - Origin.Z);

        float t = ToEnemy.X * Direction.X + ToEnemy.Y * Direction.Y + ToEnemy.Z * Direction.Z;
        if (t < 0.0f || t > ClosestT)
        {
            continue;
        }

        float ClosestX = Origin.X + Direction.X * t;
        float ClosestY = Origin.Y + Direction.Y * t;
        float ClosestZ = Origin.Z + Direction.Z * t;

        float DX = EnemyPosition.X - ClosestX;
        float DY = EnemyPosition.Y - ClosestY;
        float DZ = EnemyPosition.Z - ClosestZ;
        float DistanceSq = DX * DX + DY * DY + DZ * DZ;

        const float HitRadius = 0.6f;
        if (DistanceSq <= HitRadius * HitRadius)
        {
            ClosestT = t;
            ClosestEnemy = Enemy;
        }
    }

    if (ClosestEnemy != 0)
    {
        ClosestEnemy->ApplyDamage(DamageAmount);
    }
}

const APlayer *DGameScene::GetPlayer() const
{
    return Player;
}

float DGameScene::GetTileSize() const
{
    return TileSize;
}

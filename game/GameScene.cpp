#include "GameScene.h"

#include "actors/Enemy.h"
#include "level/LevelGeometry.h"
#include "actors/Player.h"

DGameScene::DGameScene()
    : DScene()
    , Geometry(0)
    , LevelCollision(0)
    , Player(0)
    , Enemies()
    , Doors()
{
}

DGameScene::~DGameScene()
{
    if (LevelCollision != 0)
    {
        delete LevelCollision;
        LevelCollision = 0;
    }

    if (Geometry != 0)
    {
        delete Geometry;
        Geometry = 0;
    }
}

void DGameScene::SetLevel(DLevelGeometry *InGeometry, DLevelCollision *InLevelCollision)
{
    Geometry = InGeometry;
    LevelCollision = InLevelCollision;
}

const DLevelGeometry *DGameScene::GetLevelMap() const
{
    return Geometry;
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

FDoorState *DGameScene::CreateDoorState()
{
    Doors.push_back(FDoorState());
    return &Doors.back();
}

FDoorState *DGameScene::FindDoorStateByLinedef(int LinedefIndex)
{
    for (size_t Index = 0; Index < Doors.size(); ++Index)
    {
        if (Doors[Index].LinedefIndex == LinedefIndex)
        {
            return &Doors[Index];
        }
    }

    return 0;
}

void DGameScene::ReserveDoors(int Capacity)
{
    if (Capacity > 0)
    {
        Doors.reserve(static_cast<size_t>(Capacity));
    }
}

void DGameScene::ToggleDoorByTag(int Tag)
{
    for (size_t Index = 0; Index < Doors.size(); ++Index)
    {
        FDoorState &Door = Doors[Index];
        if (Door.Tag != Tag)
        {
            continue;
        }

        if (Door.OpenAmount <= 0.0f)
        {
            Door.bIsOpening = true;
            Door.bIsClosing = false;
        }
        else if (Door.OpenAmount >= 1.0f)
        {
            Door.bIsOpening = false;
            Door.bIsClosing = true;
        }
        else
        {
            Door.bIsOpening = !Door.bIsOpening;
            Door.bIsClosing = !Door.bIsOpening;
        }
    }
}

void DGameScene::ToggleNearestDoor(const FVector3 &Position, float MaxDistance)
{
    if (MaxDistance <= 0.0f)
    {
        return;
    }

    float MaxDistanceSq = MaxDistance * MaxDistance;
    int BestTag = -1;
    float BestDistSq = MaxDistanceSq;

    for (size_t Index = 0; Index < Doors.size(); ++Index)
    {
        const FDoorState &Door = Doors[Index];
        if (Door.Tag < 0)
        {
            continue;
        }

        float DX = Door.ClosedPosition.X - Position.X;
        float DY = Door.ClosedPosition.Y - Position.Y;
        float DZ = Door.ClosedPosition.Z - Position.Z;
        float DistSq = DX * DX + DY * DY + DZ * DZ;

        if (DistSq < BestDistSq)
        {
            BestDistSq = DistSq;
            BestTag = Door.Tag;
        }
    }

    if (BestTag >= 0)
    {
        ToggleDoorByTag(BestTag);
    }
}

bool DGameScene::IsDoorClosed(int LinedefIndex) const
{
    for (size_t Index = 0; Index < Doors.size(); ++Index)
    {
        const FDoorState &Door = Doors[Index];
        if (Door.LinedefIndex != LinedefIndex)
        {
            continue;
        }

        if (Door.OpenAmount <= 0.0f && !Door.bIsOpening)
        {
            return true;
        }

        return false;
    }

    return false;
}

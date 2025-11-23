#include "GameScene.h"

#include "actors/Enemy.h"
#include "actors/KeyActor.h"
#include "core/GUIUtility.h"
#include "level/LevelGeometry.h"
#include "actors/Player.h"

DGameScene::DGameScene()
    : DScene()
    , Geometry(0)
    , LevelCollision(0)
    , Player(0)
    , Enemies()
    , Doors()
    , Keys()
    , HudMessage()
    , HudMessageExpireTime(0.0)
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

void DGameScene::AddKey(AKeyActor *InKey)
{
    if (InKey == 0)
    {
        return;
    }

    Keys.push_back(InKey);
}

void DGameScene::RemoveKey(AKeyActor *InKey)
{
    if (InKey == 0)
    {
        return;
    }

    for (size_t Index = 0; Index < Keys.size(); ++Index)
    {
        if (Keys[Index] == InKey)
        {
            Keys.erase(Keys.begin() + static_cast<long>(Index));
            break;
        }
    }
}

void DGameScene::ShowHudMessage(const std::string &InMessage, double DurationSeconds)
{
    if (InMessage.empty())
    {
        return;
    }

    if (DurationSeconds <= 0.0)
    {
        DurationSeconds = 1.0;
    }

    HudMessage = InMessage;

    double CurrentTime = DGUIUtility::GetTime();
    HudMessageExpireTime = CurrentTime + DurationSeconds;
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

FDoorState *DGameScene::FindNearestDoor(const FVector3 &Position, float MaxDistance)
{
    if (MaxDistance <= 0.0f)
    {
        return 0;
    }

    float MaxDistanceSq = MaxDistance * MaxDistance;
    int BestIndex = -1;
    float BestDistSq = MaxDistanceSq;

    for (size_t Index = 0; Index < Doors.size(); ++Index)
    {
        const FDoorState &Door = Doors[Index];
        if (Door.Tag < 0)
        {
            continue;
        }

        float DX = Door.ClosedPosition.X - Position.X;
        float DZ = Door.ClosedPosition.Z - Position.Z;
        float DistSq = DX * DX + DZ * DZ;

        if (DistSq < BestDistSq)
        {
            BestDistSq = DistSq;
            BestIndex = static_cast<int>(Index);
        }
    }

    if (BestIndex >= 0)
    {
        return &Doors[static_cast<size_t>(BestIndex)];
    }

    return 0;
}

AKeyActor *DGameScene::FindNearestKey(const FVector3 &Position, float MaxDistance)
{
    if (MaxDistance <= 0.0f)
    {
        return 0;
    }

    float MaxDistanceSq = MaxDistance * MaxDistance;
    int BestIndex = -1;
    float BestDistSq = MaxDistanceSq;

    for (size_t Index = 0; Index < Keys.size(); ++Index)
    {
        AKeyActor *Key = Keys[Index];
        if (Key == 0)
        {
            continue;
        }

        const FTransform &KeyTransform = Key->GetTransform();
        const FVector3 &KeyPosition = KeyTransform.Position;

        float DX = KeyPosition.X - Position.X;
        float DZ = KeyPosition.Z - Position.Z;
        float DistSq = DX * DX + DZ * DZ;

        if (DistSq < BestDistSq)
        {
            BestDistSq = DistSq;
            BestIndex = static_cast<int>(Index);
        }
    }

    if (BestIndex >= 0)
    {
        return Keys[static_cast<size_t>(BestIndex)];
    }

    return 0;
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

void DGameScene::OnGui()
{
    double CurrentTime = DGUIUtility::GetTime();
    bool bHasMessage = !HudMessage.empty() && (HudMessageExpireTime <= 0.0 || CurrentTime < HudMessageExpireTime);

    if (bHasMessage)
    {
        float ScreenWidth = 0.0f;
        float ScreenHeight = 0.0f;
        DGUIUtility::GetDisplaySize(ScreenWidth, ScreenHeight);

        float TextWidth = 0.0f;
        float TextHeight = 0.0f;
        DGUIUtility::CalculateTextSize(HudMessage.c_str(), TextWidth, TextHeight);

        float X = (ScreenWidth - TextWidth) * 0.5f;
        float Y = ScreenHeight * 0.8f;

        DGUIUtility::BeginHudWindow("HUD_Message", X, Y);

        DGUIUtility::SetWindowFontScale(2.0f);
        DGUIUtility::Text("%s", HudMessage.c_str());
        DGUIUtility::SetWindowFontScale(1.0f);

        DGUIUtility::EndHudWindow();

        if (HudMessageExpireTime > 0.0 && CurrentTime >= HudMessageExpireTime)
        {
            HudMessage.clear();
            HudMessageExpireTime = 0.0;
        }
    }
}

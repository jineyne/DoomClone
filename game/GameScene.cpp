#include "GameScene.h"

#include "actors/Enemy.h"
#include "actors/KeyActor.h"
#include "core/GUIUtility.h"
#include "level/LevelGeometry.h"
#include "actors/Player.h"
#include "graphics/Camera.h"
#include "math/Matrix.h"

namespace
{
    bool ProjectWorldToScreen(const FVector3 &WorldPosition,
                              const DCamera *Camera,
                              float ScreenWidth,
                              float ScreenHeight,
                              float &OutX,
                              float &OutY)
    {
        if (Camera == 0 || ScreenWidth <= 0.0f || ScreenHeight <= 0.0f)
        {
            return false;
        }

        const FMatrix4 &View = Camera->GetViewMatrix();
        const FMatrix4 &Projection = Camera->GetProjectionMatrix();

        FMatrix4 ViewProjection = Projection * View;

        float X = WorldPosition.X;
        float Y = WorldPosition.Y;
        float Z = WorldPosition.Z;
        float W = 1.0f;

        float ClipX = ViewProjection.M[0 * 4 + 0] * X + ViewProjection.M[1 * 4 + 0] * Y +
                      ViewProjection.M[2 * 4 + 0] * Z + ViewProjection.M[3 * 4 + 0] * W;
        float ClipY = ViewProjection.M[0 * 4 + 1] * X + ViewProjection.M[1 * 4 + 1] * Y +
                      ViewProjection.M[2 * 4 + 1] * Z + ViewProjection.M[3 * 4 + 1] * W;
        float ClipZ = ViewProjection.M[0 * 4 + 2] * X + ViewProjection.M[1 * 4 + 2] * Y +
                      ViewProjection.M[2 * 4 + 2] * Z + ViewProjection.M[3 * 4 + 2] * W;
        float ClipW = ViewProjection.M[0 * 4 + 3] * X + ViewProjection.M[1 * 4 + 3] * Y +
                      ViewProjection.M[2 * 4 + 3] * Z + ViewProjection.M[3 * 4 + 3] * W;

        if (ClipW == 0.0f)
        {
            return false;
        }

        if (ClipW < 0.0f)
        {
            return false;
        }

        float InvW = 1.0f / ClipW;
        float NdcX = ClipX * InvW;
        float NdcY = ClipY * InvW;
        float NdcZ = ClipZ * InvW;

        if (NdcZ < 0.0f || NdcZ > 1.0f)
        {
            return false;
        }

        if (NdcX < -1.0f || NdcX > 1.0f ||
            NdcY < -1.0f || NdcY > 1.0f)
        {
            return false;
        }

        float ScreenX = (NdcX * 0.5f + 0.5f) * ScreenWidth;
        float ScreenY = (1.0f - (NdcY * 0.5f + 0.5f)) * ScreenHeight;

        OutX = ScreenX;
        OutY = ScreenY;

        return true;
    }
}

DGameScene::DGameScene()
    : DScene()
    , Geometry(0)
    , PhysicsWorld(0)
    , Camera(0)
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
    if (Geometry != 0)
    {
        delete Geometry;
        Geometry = 0;
    }

    if (PhysicsWorld != 0)
    {
        delete PhysicsWorld;
        PhysicsWorld = 0;
    }
}

void DGameScene::SetLevel(DLevelGeometry *InGeometry, DLevelCollision *InLevelCollision)
{
    Geometry = InGeometry;
    (void)InLevelCollision;
}

void DGameScene::SetPhysicsWorld(DPhysicsWorld *InPhysicsWorld)
{
    PhysicsWorld = InPhysicsWorld;
}

void DGameScene::SetCamera(DCamera *InCamera)
{
    Camera = InCamera;
}

const DLevelGeometry *DGameScene::GetLevelMap() const
{
    return Geometry;
}

const DPhysicsWorld *DGameScene::GetPhysicsWorld() const
{
    return PhysicsWorld;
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

    float EffectiveMaxDistance = MaxDistance;

    if (PhysicsWorld != 0)
    {
        FVector3 HitPosition;
        if (PhysicsWorld->Raycast(Origin, Direction, MaxDistance, HitPosition))
        {
            float DX = HitPosition.X - Origin.X;
            float DY = HitPosition.Y - Origin.Y;
            float DZ = HitPosition.Z - Origin.Z;
            float DistSq = DX * DX + DY * DY + DZ * DZ;
            float Dist = static_cast<float>(std::sqrt(DistSq));
            if (Dist > 0.0f && Dist < EffectiveMaxDistance)
            {
                EffectiveMaxDistance = Dist;
            }
        }
    }

    float ClosestT = EffectiveMaxDistance;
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

        double CurrentTime = DGUIUtility::GetTime();
        if (HudMessageExpireTime <= CurrentTime)
        {
            ShowHudMessage("Hit!", 0.4);
        }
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
    const APlayer *GamePlayer = GetPlayer();

    DGUIUtility::BeginHudWindow("HUD", 10.0f, 10.0f);

    if (GamePlayer != 0)
    {
        const FTransform &PlayerTransform = GamePlayer->GetTransform();
        const FVector3 &Pos = PlayerTransform.Position;
        DGUIUtility::Text("Player: (%.2f, %.2f, %.2f)", Pos.X, Pos.Y, Pos.Z);
        DGUIUtility::Text("Health: %.0f / %.0f", GamePlayer->GetHealth(), GamePlayer->GetMaxHealth());
        DGUIUtility::Text("Ammo: %d / %d", GamePlayer->GetAmmo(), GamePlayer->GetMaxAmmo());
    }
    else
    {
        DGUIUtility::Text("Player: <none>");
    }

    double CurrentTime = DGUIUtility::GetTime();

    float ScreenWidth = 0.0f;
    float ScreenHeight = 0.0f;
    DGUIUtility::GetDisplaySize(ScreenWidth, ScreenHeight);

    if (Camera != 0 && ScreenWidth > 0.0f && ScreenHeight > 0.0f)
    {
        for (size_t Index = 0; Index < Enemies.size(); ++Index)
        {
            AEnemy *Enemy = Enemies[Index];
            if (Enemy == 0 || !Enemy->IsAlive())
            {
                continue;
            }

            const FTransform &EnemyTransform = Enemy->GetTransform();
            FVector3 HeadPosition = EnemyTransform.Position;
            HeadPosition.Y += 1.2f;

            if (PhysicsWorld != 0 && GamePlayer != 0)
            {
                const FTransform &PlayerTransform = GamePlayer->GetTransform();
                const FVector3 &PlayerPosition = PlayerTransform.Position;

                if (!PhysicsWorld->HasLineOfSight(PlayerPosition, HeadPosition))
                {
                    continue;
                }
            }

            float ScreenX = 0.0f;
            float ScreenY = 0.0f;
            if (!ProjectWorldToScreen(HeadPosition, Camera, ScreenWidth, ScreenHeight, ScreenX, ScreenY))
            {
                continue;
            }

            float Health = Enemy->GetHealth();
            float MaxHealth = Enemy->GetMaxHealth();

            if (MaxHealth <= 0.0f)
            {
                continue;
            }

            float Fraction = Health / MaxHealth;
            if (Fraction < 0.0f)
            {
                Fraction = 0.0f;
            }
            if (Fraction > 1.0f)
            {
                Fraction = 1.0f;
            }

            const float BAR_WIDTH = 60.0f;
            const float BAR_HEIGHT = 6.0f;

            float WindowX = ScreenX - BAR_WIDTH * 0.5f;
            float WindowY = ScreenY - 20.0f;

            char WindowName[32];
            std::snprintf(WindowName, sizeof(WindowName), "EnemyHP_%d", static_cast<int>(Index));
            WindowName[sizeof(WindowName) - 1] = '\0';

            DGUIUtility::BeginHudWindow(WindowName, WindowX, WindowY);
            DGUIUtility::ProgressBar(Fraction, BAR_WIDTH, BAR_HEIGHT);
            DGUIUtility::EndHudWindow();
        }
    }

    DGUIUtility::EndHudWindow();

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

#pragma once

#include <string>

#include "scene/Scene.h"
#include "physics/PhysicsWorld.h"
#include "physics/LevelCollision.h"

#include <vector>

class DLevelGeometry;
class APlayer;
class AEnemy;
class ADoorActor;
class AKeyActor;
class DCamera;
struct FVector3;
struct FLevelLinedef;
enum EDoorType;

struct FDoorState
{
public:
    int LinedefIndex;
    int Tag;
    EDoorType Type;
    float OpenAmount;
    float OpenSpeed;
    bool bIsOpening;
    bool bIsClosing;
    ADoorActor *DoorActor;
    FVector3 ClosedPosition;
    float VerticalOpenHeight;
    FVector3 SlideDirection;
    float SlideDistance;
    bool bLocked;
    std::string RequiredKey;

public:
    FDoorState()
        : LinedefIndex(-1)
        , Tag(-1)
        , Type()
        , OpenAmount(0.0f)
        , OpenSpeed(2.0f)
        , bIsOpening(false)
        , bIsClosing(false)
        , DoorActor(0)
        , ClosedPosition()
        , VerticalOpenHeight(0.0f)
        , SlideDirection()
        , SlideDistance(0.0f)
        , bLocked(false)
        , RequiredKey()
    {
    }
};

class DGameScene : public DScene, public IDoorQuery
{
private:
    DLevelGeometry *Geometry;
    DPhysicsWorld *PhysicsWorld;
    DCamera *Camera;
    APlayer *Player;
    std::vector<AEnemy *> Enemies;
    std::vector<FDoorState> Doors;
    std::vector<AKeyActor *> Keys;
    std::string HudMessage;
    double HudMessageExpireTime;

public:
    DGameScene();
    virtual ~DGameScene();

public:
    void SetLevel(DLevelGeometry *InGeometry, DLevelCollision *InLevelCollision);
    void SetPhysicsWorld(DPhysicsWorld *InPhysicsWorld);
    void SetCamera(DCamera *InCamera);
    void SetPlayer(APlayer *InPlayer);
    void AddEnemy(AEnemy *InEnemy);
    void AddKey(AKeyActor *InKey);

    void ApplyHitscanDamage(const FVector3 &Origin, const FVector3 &Direction, float MaxDistance, float DamageAmount);

    const DLevelGeometry *GetLevelMap() const;
    const DPhysicsWorld *GetPhysicsWorld() const;
    const APlayer *GetPlayer() const;

public:
    void ShowHudMessage(const std::string &InMessage, double DurationSeconds);

public:
    FDoorState *CreateDoorState();
    FDoorState *FindDoorStateByLinedef(int LinedefIndex);
    void ReserveDoors(int Capacity);
    void ToggleDoorByTag(int Tag);
    FDoorState *FindNearestDoor(const FVector3 &Position, float MaxDistance);
    AKeyActor *FindNearestKey(const FVector3 &Position, float MaxDistance);
    void RemoveKey(AKeyActor *InKey);

public:
    virtual bool IsDoorClosed(int LinedefIndex) const override;
    virtual void OnGui() override;
};

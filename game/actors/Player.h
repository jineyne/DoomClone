#pragma once

#include "scene/Actor.h"

#include <string>
#include <vector>

class DInput;
class DCamera;
class DLevelCollision;
class DGameScene;
struct FDoorState;

class APlayer : public AActor
{
private:
    DInput *Input;
    DCamera *Camera;
    const DLevelCollision *Collision;
    DGameScene *GameScene;
    float BaseMoveSpeed;
    float CurrentMoveSpeed;
    float RotationSpeed;
    float YawRadians;
    float PitchRadians;
    float MouseSensitivity;
    float Acceleration;
    float Deceleration;
    float WalkTime;
    bool bWasFirePressed;
    bool bWasInteractPressed;
    std::vector<std::string> Keys;
    float Health;
    float MaxHealth;
    int Ammo;
    int MaxAmmo;

public:
    APlayer(DInput *InInput, DCamera *InCamera, const DLevelCollision *InCollision, DGameScene *InGameScene);
    virtual ~APlayer();

public:
    virtual void Update(double DeltaTime) override;

public:
    void AddKey(const std::string &KeyId);
    bool HasKey(const std::string &KeyId) const;

public:
    float GetHealth() const;
    float GetMaxHealth() const;
    int GetAmmo() const;
    int GetMaxAmmo() const;
};

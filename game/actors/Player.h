#pragma once

#include "scene/Actor.h"

class DInput;
class DCamera;
class DLevelCollision;
class DGameScene;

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

public:
    APlayer(DInput *InInput, DCamera *InCamera, const DLevelCollision *InCollision, DGameScene *InGameScene);
    virtual ~APlayer();

public:
    virtual void Update(double DeltaTime) override;
};

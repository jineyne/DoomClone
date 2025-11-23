#pragma once

#include "scene/Actor.h"

class DInput;
class DCamera;
class DLevelCollision;

class APlayer : public AActor
{
private:
    DInput *Input;
    DCamera *Camera;
    const DLevelCollision *Collision;
    float BaseMoveSpeed;
    float CurrentMoveSpeed;
    float RotationSpeed;
    float YawRadians;
    float PitchRadians;
    float MouseSensitivity;
    float Acceleration;
    float Deceleration;
    float WalkTime;

public:
    APlayer(DInput *InInput, DCamera *InCamera, const DLevelCollision *InCollision);
    virtual ~APlayer();

public:
    virtual void Update(double DeltaTime) override;
};


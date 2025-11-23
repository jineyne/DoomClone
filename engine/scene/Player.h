#pragma once

#include "scene/Actor.h"

class DInput;
class DCamera;

class APlayer : public AActor
{
private:
    DInput *Input;
    DCamera *Camera;
    float MoveSpeed;
    float RotationSpeed;
    float YawRadians;

public:
    APlayer(DInput *InInput, DCamera *InCamera);
    virtual ~APlayer();

public:
    virtual void Update(double DeltaTime) override;
};


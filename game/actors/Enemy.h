#pragma once

#include "scene/Actor.h"
#include "graphics/Material.h"

class DMesh;
class DShaderProgram;
class DGameScene;

class AEnemy : public AActor
{
private:
    DMesh *Mesh;
    DMaterial Material;
    DShaderProgram *Shader;
    DGameScene *GameScene;
    float MoveSpeed;
    float BaseHeight;
    float BobTime;
    float DetectionRadius;
    float StopDistance;
    float Health;
    float MaxHealth;
    bool bIsAlive;

public:
    AEnemy(DMesh *InMesh, DTexture *InTexture, DShaderProgram *InShader, DGameScene *InGameScene);
    virtual ~AEnemy();

public:
    virtual void Update(double DeltaTime) override;
    virtual void SubmitRender(class DRenderer *Renderer) override;

public:
    void ApplyDamage(float Amount);
    bool IsAlive() const;
    float GetHealth() const;
    float GetMaxHealth() const;
};

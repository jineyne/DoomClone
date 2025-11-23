#pragma once

#include "scene/Actor.h"

class DMesh;
class DTexture;
class DShaderProgram;

class AEnemy : public AActor
{
private:
    DMesh *Mesh;
    DTexture *Texture;
    DShaderProgram *Shader;
    float MoveSpeed;
    float BaseHeight;
    float BobTime;

public:
    AEnemy(DMesh *InMesh, DTexture *InTexture, DShaderProgram *InShader);
    virtual ~AEnemy();

public:
    virtual void Update(double DeltaTime) override;
    virtual void SubmitRender(class DRenderer *Renderer) override;
};


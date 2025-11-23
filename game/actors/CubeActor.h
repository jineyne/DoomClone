#pragma once

#include "scene/Actor.h"

class DMesh;
class DTexture;
class DShaderProgram;

class ACubeActor : public AActor
{
private:
    DMesh *Mesh;
    DTexture *Texture;
    DShaderProgram *Shader;
    float RotationRadians;

public:
    ACubeActor(DMesh *InMesh, DTexture *InTexture, DShaderProgram *InShader);
    virtual ~ACubeActor();

public:
    virtual void Update(double DeltaTime) override;
    virtual void SubmitRender(class DRenderer *Renderer) override;
};


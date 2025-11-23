#pragma once

#include "scene/Actor.h"

class DMesh;
class DTexture;
class DShaderProgram;

class ACeilingActor : public AActor
{
private:
    DMesh *Mesh;
    DTexture *Texture;
    DShaderProgram *Shader;

public:
    ACeilingActor(DMesh *InMesh, DTexture *InTexture, DShaderProgram *InShader);
    virtual ~ACeilingActor();

public:
    virtual void Update(double DeltaTime) override;
    virtual void SubmitRender(class DRenderer *Renderer) override;
};


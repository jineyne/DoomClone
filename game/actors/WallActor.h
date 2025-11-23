#pragma once

#include "scene/Actor.h"

class DMesh;
class DTexture;
class DShaderProgram;

class AWallActor : public AActor
{
private:
    DMesh *Mesh;
    DTexture *Texture;
    DShaderProgram *Shader;

public:
    AWallActor(DMesh *InMesh, DTexture *InTexture, DShaderProgram *InShader);
    virtual ~AWallActor();

public:
    virtual void Update(double DeltaTime) override;
    virtual void SubmitRender(class DRenderer *Renderer) override;
};


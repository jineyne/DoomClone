#pragma once

#include "scene/Actor.h"
#include "graphics/Material.h"

class DMesh;
class DShaderProgram;

class AWallActor : public AActor
{
private:
    DMesh *Mesh;
    DMaterial Material;
    DShaderProgram *Shader;

public:
    AWallActor(DMesh *InMesh, DTexture *InTexture, DShaderProgram *InShader);
    virtual ~AWallActor();

public:
    virtual void Update(double DeltaTime) override;
    virtual void SubmitRender(class DRenderer *Renderer) override;
};

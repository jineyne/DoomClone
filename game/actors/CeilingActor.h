#pragma once

#include "scene/Actor.h"
#include "graphics/Material.h"

class DMesh;
class DShaderProgram;

class ACeilingActor : public AActor
{
private:
    DMesh *Mesh;
    DMaterial Material;
    DShaderProgram *Shader;

public:
    ACeilingActor(DMesh *InMesh, DTexture *InTexture, DShaderProgram *InShader);
    virtual ~ACeilingActor();

public:
    virtual void Update(double DeltaTime) override;
    virtual void SubmitRender(class DRenderer *Renderer) override;
};

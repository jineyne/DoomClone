#pragma once

#include "scene/Actor.h"
#include "graphics/Material.h"

class DMesh;
class DShaderProgram;

class ACubeActor : public AActor
{
private:
    DMesh *Mesh;
    DMaterial Material;
    DShaderProgram *Shader;
    float RotationRadians;

public:
    ACubeActor(DMesh *InMesh, DTexture *InTexture, DShaderProgram *InShader);
    virtual ~ACubeActor();

public:
    virtual void Update(double DeltaTime) override;
    virtual void SubmitRender(class DRenderer *Renderer) override;
};

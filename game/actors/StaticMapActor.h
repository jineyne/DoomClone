#pragma once

#include "scene/Actor.h"
#include "graphics/Material.h"

class DMesh;
class DTexture;
class DShaderProgram;
class DRenderer;

class AStaticMapActor : public AActor
{
private:
    DMesh *Mesh;
    DMaterial Material;
    DShaderProgram *Shader;

public:
    AStaticMapActor(DMesh *InMesh, DTexture *InTexture, DShaderProgram *InShader);
    virtual ~AStaticMapActor();

public:
    virtual void SubmitRender(DRenderer *Renderer) override;
};

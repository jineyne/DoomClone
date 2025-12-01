#pragma once

#include "scene/Actor.h"
#include "graphics/Material.h"

class DMesh;
class DShaderProgram;
class DRenderer;
struct FDoorState;

class ADoorActor : public AActor
{
private:
    DMesh *Mesh;
    DMaterial Material;
    DShaderProgram *Shader;
    FDoorState *DoorState;

public:
    ADoorActor(DMesh *InMesh, DTexture *InTexture, DShaderProgram *InShader, FDoorState *InDoorState);
    virtual ~ADoorActor();

public:
    virtual void Update(double DeltaTime) override;
    virtual void SubmitRender(DRenderer *Renderer) override;
};

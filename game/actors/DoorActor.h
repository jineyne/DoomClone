#pragma once

#include "scene/Actor.h"

class DMesh;
class DTexture;
class DShaderProgram;
class DRenderer;
struct FDoorState;

class ADoorActor : public AActor
{
private:
    DMesh *Mesh;
    DTexture *Texture;
    DShaderProgram *Shader;
    FDoorState *DoorState;

public:
    ADoorActor(DMesh *InMesh, DTexture *InTexture, DShaderProgram *InShader, FDoorState *InDoorState);
    virtual ~ADoorActor();

public:
    virtual void Update(double DeltaTime) override;
    virtual void SubmitRender(DRenderer *Renderer) override;
};


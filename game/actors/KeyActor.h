#pragma once

#include "scene/Actor.h"
#include "graphics/Material.h"

#include <string>

class DMesh;
class DShaderProgram;
class DRenderer;
class APlayer;
class DGameScene;

class AKeyActor : public AActor
{
private:
    DMesh *Mesh;
    DMaterial Material;
    DShaderProgram *Shader;
    DGameScene *GameScene;
    std::string KeyId;
    bool bCollected;

public:
    AKeyActor(DMesh *InMesh, DTexture *InTexture, DShaderProgram *InShader, DGameScene *InGameScene, const std::string &InKeyId);
    virtual ~AKeyActor();

public:
    virtual void Update(double DeltaTime) override;
    virtual void SubmitRender(DRenderer *Renderer) override;

public:
    void Collect(APlayer *Player);
};

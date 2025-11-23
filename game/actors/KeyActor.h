#pragma once

#include "scene/Actor.h"

#include <string>

class DMesh;
class DTexture;
class DShaderProgram;
class DRenderer;
class APlayer;

class AKeyActor : public AActor
{
private:
    DMesh *Mesh;
    DTexture *Texture;
    DShaderProgram *Shader;
    std::string KeyId;
    bool bCollected;

public:
    AKeyActor(DMesh *InMesh, DTexture *InTexture, DShaderProgram *InShader, const std::string &InKeyId);
    virtual ~AKeyActor();

public:
    virtual void Update(double DeltaTime) override;
    virtual void SubmitRender(DRenderer *Renderer) override;

public:
    void Collect(APlayer *Player);
    bool IsCollected() const;
};

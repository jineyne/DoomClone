#include "actors/KeyActor.h"

#include <cmath>

#include "actors/Player.h"
#include "graphics/Mesh.h"
#include "graphics/Renderer.h"
#include "graphics/ShaderProgram.h"
#include "graphics/Texture.h"

AKeyActor::AKeyActor(DMesh *InMesh, DTexture *InTexture, DShaderProgram *InShader, const std::string &InKeyId)
    : AActor()
    , Mesh(InMesh)
    , Texture(InTexture)
    , Shader(InShader)
    , KeyId(InKeyId)
    , bCollected(false)
{
}

AKeyActor::~AKeyActor()
{
}

void AKeyActor::Update(double DeltaTime)
{
    if (bCollected)
    {
        return;
    }

    (void)DeltaTime;
}

void AKeyActor::SubmitRender(DRenderer *Renderer)
{
    if (bCollected)
    {
        return;
    }

    if (Renderer == 0 || Mesh == 0 || Shader == 0)
    {
        return;
    }

    FRenderElement Element;
    Element.Mesh = Mesh;
    Element.Texture = Texture;
    Element.Shader = Shader;
    Element.WorldMatrix = Transform.ToMatrix();
    Element.bDepthTest = true;
    Element.bTransparent = false;

    Renderer->Submit(Element);
}

void AKeyActor::Collect(APlayer *Player)
{
    if (bCollected || Player == 0)
    {
        return;
    }

    Player->AddKey(KeyId);
    bCollected = true;
}

bool AKeyActor::IsCollected() const
{
    return bCollected;
}

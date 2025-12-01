#include "actors/KeyActor.h"

#include <cmath>

#include "GameScene.h"
#include "actors/Player.h"
#include "graphics/Mesh.h"
#include "graphics/Renderer.h"
#include "graphics/ShaderProgram.h"
#include "graphics/Texture.h"
#include "graphics/Material.h"

AKeyActor::AKeyActor(DMesh *InMesh, DTexture *InTexture, DShaderProgram *InShader, DGameScene *InGameScene, const std::string &InKeyId)
    : AActor()
    , Mesh(InMesh)
    , Material()
    , Shader(InShader)
    , GameScene(InGameScene)
    , KeyId(InKeyId)
    , bCollected(false)
{
    Material.BaseTexture = InTexture;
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
    Element.Material = &Material;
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

    if (GameScene != 0)
    {
        if (!KeyId.empty())
        {
            GameScene->ShowHudMessage(std::string("Picked up key: ") + KeyId, 2.0);
        }
        else
        {
            GameScene->ShowHudMessage("Picked up key", 2.0);
        }

        GameScene->RemoveKey(this);
    }

    Destroy();
}

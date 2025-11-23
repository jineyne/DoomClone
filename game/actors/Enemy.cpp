#include "actors/Enemy.h"

#include <cmath>

#include "graphics/Mesh.h"
#include "graphics/ShaderProgram.h"
#include "graphics/Texture.h"
#include "graphics/Renderer.h"

AEnemy::AEnemy(DMesh *InMesh, DTexture *InTexture, DShaderProgram *InShader)
    : AActor()
    , Mesh(InMesh)
    , Texture(InTexture)
    , Shader(InShader)
    , MoveSpeed(0.5f)
    , BaseHeight(0.0f)
    , BobTime(0.0f)
{
}

AEnemy::~AEnemy()
{
}

void AEnemy::Update(double DeltaTime)
{
    float Delta = static_cast<float>(DeltaTime);

    if (BobTime == 0.0f)
    {
        BaseHeight = Transform.Position.Y;
    }

    BobTime += Delta * 2.0f;
    float BobOffset = static_cast<float>(std::sin(BobTime)) * 0.1f;

    Transform.Position.Y = BaseHeight + BobOffset;
}

void AEnemy::SubmitRender(DRenderer *Renderer)
{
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


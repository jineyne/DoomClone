#include "actors/CubeActor.h"

#include "graphics/Mesh.h"
#include "graphics/ShaderProgram.h"
#include "graphics/Texture.h"
#include "graphics/Renderer.h"

ACubeActor::ACubeActor(DMesh *InMesh, DTexture *InTexture, DShaderProgram *InShader)
    : AActor()
    , Mesh(InMesh)
    , Texture(InTexture)
    , Shader(InShader)
    , RotationRadians(0.0f)
{
}

ACubeActor::~ACubeActor()
{
}

void ACubeActor::Update(double DeltaTime)
{
    RotationRadians += static_cast<float>(DeltaTime) * 1.0f;
    FVector3 Euler(0.0f, RotationRadians, 0.0f);
    Transform.SetRotationFromEuler(Euler);
}

void ACubeActor::SubmitRender(DRenderer *Renderer)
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


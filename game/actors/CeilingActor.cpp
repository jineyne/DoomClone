#include "actors/CeilingActor.h"

#include "graphics/Mesh.h"
#include "graphics/ShaderProgram.h"
#include "graphics/Texture.h"
#include "graphics/Renderer.h"

ACeilingActor::ACeilingActor(DMesh *InMesh, DTexture *InTexture, DShaderProgram *InShader)
    : AActor()
    , Mesh(InMesh)
    , Texture(InTexture)
    , Shader(InShader)
{
}

ACeilingActor::~ACeilingActor()
{
}

void ACeilingActor::Update(double DeltaTime)
{
    (void)DeltaTime;
}

void ACeilingActor::SubmitRender(DRenderer *Renderer)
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

    const float UNITS_PER_TILE = 1.0f;
    float Width = Transform.Scale.X;
    float Depth = Transform.Scale.Y;
    Element.TilingU = Width / UNITS_PER_TILE;
    Element.TilingV = Depth / UNITS_PER_TILE;

    Renderer->Submit(Element);
}

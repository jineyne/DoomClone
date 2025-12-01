#include "actors/WallActor.h"

#include "graphics/Mesh.h"
#include "graphics/ShaderProgram.h"
#include "graphics/Texture.h"
#include "graphics/Material.h"
#include "graphics/Renderer.h"

AWallActor::AWallActor(DMesh *InMesh, DTexture *InTexture, DShaderProgram *InShader)
    : AActor()
    , Mesh(InMesh)
    , Material()
    , Shader(InShader)
{
    Material.BaseTexture = InTexture;
}

AWallActor::~AWallActor()
{
}

void AWallActor::Update(double DeltaTime)
{
    (void)DeltaTime;
}

void AWallActor::SubmitRender(DRenderer *Renderer)
{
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

    const float UNITS_PER_TILE = 1.0f;
    float Length = Transform.Scale.X;
    float Height = Transform.Scale.Y;
    Material.TilingU = Length / UNITS_PER_TILE;
    Material.TilingV = Height / UNITS_PER_TILE;

    Renderer->Submit(Element);
}

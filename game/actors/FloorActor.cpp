#include "actors/FloorActor.h"

#include "graphics/Mesh.h"
#include "graphics/ShaderProgram.h"
#include "graphics/Texture.h"
#include "graphics/Material.h"
#include "graphics/Renderer.h"

AFloorActor::AFloorActor(DMesh *InMesh, DTexture *InTexture, DShaderProgram *InShader)
    : AActor()
    , Mesh(InMesh)
    , Material()
    , Shader(InShader)
{
    Material.BaseTexture = InTexture;
}

AFloorActor::~AFloorActor()
{
}

void AFloorActor::Update(double DeltaTime)
{
    (void)DeltaTime;
}

void AFloorActor::SubmitRender(DRenderer *Renderer)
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
    float Width = Transform.Scale.X;
    float Depth = Transform.Scale.Y;
    Material.TilingU = Width / UNITS_PER_TILE;
    Material.TilingV = Depth / UNITS_PER_TILE;

    Renderer->Submit(Element);
}

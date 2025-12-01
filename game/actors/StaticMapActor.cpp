#include "actors/StaticMapActor.h"

#include "graphics/Mesh.h"
#include "graphics/ShaderProgram.h"
#include "graphics/Texture.h"
#include "graphics/Renderer.h"

AStaticMapActor::AStaticMapActor(DMesh *InMesh, DTexture *InTexture, DShaderProgram *InShader)
    : AActor()
    , Mesh(InMesh)
    , Material()
    , Shader(InShader)
{
    Material.BaseTexture = InTexture;
    Material.TilingU = 1.0f;
    Material.TilingV = 1.0f;
}

AStaticMapActor::~AStaticMapActor()
{
}

void AStaticMapActor::SubmitRender(DRenderer *Renderer)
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
    Element.bCastShadow = true;

    Renderer->Submit(Element);
}

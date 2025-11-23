#include "graphics/Renderer.h"

#include <glad/glad.h>

#include "graphics/Mesh.h"
#include "graphics/ShaderProgram.h"
#include "graphics/Texture.h"

DRenderer::DRenderer()
    : RenderQueue()
    , ViewProjection(FMatrix4::Identity())
{
}

DRenderer::~DRenderer()
{
}

void DRenderer::Submit(const FRenderElement &Element)
{
    RenderQueue.push_back(Element);
}

void DRenderer::SetViewProjection(const FMatrix4 &InViewProjection)
{
    ViewProjection = InViewProjection;
}

void DRenderer::RenderAll()
{
    for (size_t Index = 0; Index < RenderQueue.size(); ++Index)
    {
        const FRenderElement &Element = RenderQueue[Index];

        if (Element.Shader == 0 || Element.Mesh == 0)
        {
            continue;
        }

        ApplyRenderState(Element);

        FMatrix4 MVP = ViewProjection * Element.WorldMatrix;

        Element.Shader->Use();
        Element.Shader->SetMat4("u_MVP", MVP.Data());
        Element.Shader->SetInt("u_Texture", 0);
        Element.Shader->SetVec2("u_Tiling", Element.TilingU, Element.TilingV);

        if (Element.Texture != 0)
        {
            Element.Texture->Bind(0);
        }

        Element.Mesh->Draw();
    }

    RenderQueue.clear();
}

void DRenderer::ApplyRenderState(const FRenderElement &Element)
{
    if (Element.bDepthTest)
    {
        glEnable(GL_DEPTH_TEST);
    }
    else
    {
        glDisable(GL_DEPTH_TEST);
    }

    if (Element.bTransparent)
    {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }
    else
    {
        glDisable(GL_BLEND);
    }
}

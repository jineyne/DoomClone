#include "graphics/Renderer.h"

#include <glad/glad.h>

#include "graphics/Mesh.h"
#include "graphics/Material.h"
#include "graphics/ShaderProgram.h"
#include "graphics/Texture.h"

DRenderer::DRenderer()
    : RenderQueue()
    , ViewProjection(FMatrix4::Identity())
    , CameraPosition(0.0f, 0.0f, 0.0f)
    , DirectionalLight()
    , LightSpaceMatrix(FMatrix4::Identity())
    , ShadowMapFBO(0)
    , ShadowMapTexture(0)
    , ShadowMapResolution(1024)
    , ShadowBias(0.0015f)
    , ShadowFilterRadius(1.5f)
    , ShadowSlopeBias(0.0025f)
    , bShadowsEnabled(true)
    , ShadowDepthShader()
    , DefaultMaterial()
{
    InitializeShadowResources();
}

DRenderer::~DRenderer()
{
    if (ShadowMapTexture != 0)
    {
        glDeleteTextures(1, &ShadowMapTexture);
        ShadowMapTexture = 0;
    }

    if (ShadowMapFBO != 0)
    {
        glDeleteFramebuffers(1, &ShadowMapFBO);
        ShadowMapFBO = 0;
    }
}

void DRenderer::Submit(const FRenderElement &Element)
{
    RenderQueue.push_back(Element);
}

void DRenderer::SetViewProjection(const FMatrix4 &InViewProjection)
{
    ViewProjection = InViewProjection;
}

void DRenderer::SetCameraPosition(const FVector3 &InCameraPosition)
{
    CameraPosition = InCameraPosition;
}

void DRenderer::SetDirectionalLight(const FDirectionalLight &InLight)
{
    DirectionalLight = InLight;
}

void DRenderer::SetShadowParameters(float InBias, float InFilterRadius)
{
    ShadowBias = InBias;
    ShadowFilterRadius = InFilterRadius;
}

void DRenderer::SetShadowSlopeBias(float InSlopeBias)
{
    ShadowSlopeBias = InSlopeBias;
}

void DRenderer::SetShadowsEnabled(bool bEnabled)
{
    bShadowsEnabled = bEnabled;
}

void DRenderer::RenderAll()
{
    UpdateLightSpaceMatrix();

    if (bShadowsEnabled)
    {
        RenderShadowPass();
    }

    for (size_t Index = 0; Index < RenderQueue.size(); ++Index)
    {
        const FRenderElement &Element = RenderQueue[Index];

        if (Element.Shader == 0 || Element.Mesh == 0)
        {
            continue;
        }

        ApplyRenderState(Element);

        Element.Shader->Use();
        Element.Shader->SetMat4("u_Model", Element.WorldMatrix.Data());
        Element.Shader->SetMat4("u_ViewProjection", ViewProjection.Data());
        Element.Shader->SetMat4("u_LightSpaceMatrix", LightSpaceMatrix.Data());
        Element.Shader->SetVec3("u_LightDirection", DirectionalLight.Direction.X, DirectionalLight.Direction.Y, DirectionalLight.Direction.Z);
        Element.Shader->SetVec3("u_LightColor", DirectionalLight.Color.X, DirectionalLight.Color.Y, DirectionalLight.Color.Z);
        Element.Shader->SetFloat("u_LightIntensity", DirectionalLight.Intensity);
        Element.Shader->SetVec3("u_ViewPos", CameraPosition.X, CameraPosition.Y, CameraPosition.Z);
        Element.Shader->SetInt("u_ShadowMap", 1);
        Element.Shader->SetFloat("u_ShadowBias", ShadowBias);
        Element.Shader->SetFloat("u_ShadowFilterRadius", ShadowFilterRadius);
        Element.Shader->SetFloat("u_ShadowSlopeBias", ShadowSlopeBias);
        if (ShadowMapResolution > 0)
        {
            float Texel = 1.0f / static_cast<float>(ShadowMapResolution);
            Element.Shader->SetVec2("u_ShadowTexelSize", Texel, Texel);
        }

        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, ShadowMapTexture);

        const DMaterial *Material = Element.Material != 0 ? Element.Material : &DefaultMaterial;
        ApplyMaterial(Material, Element.Shader);

        Element.Mesh->Draw();
    }

    RenderQueue.clear();
}

bool DRenderer::InitializeShadowResources()
{
    glGenFramebuffers(1, &ShadowMapFBO);
    glGenTextures(1, &ShadowMapTexture);

    glBindTexture(GL_TEXTURE_2D, ShadowMapTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, ShadowMapResolution, ShadowMapResolution, 0, GL_DEPTH_COMPONENT, GL_FLOAT, 0);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float BorderColor[] = {1.0f, 1.0f, 1.0f, 1.0f};
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, BorderColor);

    glBindFramebuffer(GL_FRAMEBUFFER, ShadowMapFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, ShadowMapTexture, 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);

    bool bStatusOk = (glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    const char *DepthVertex =
        "#version 330 core\n"
        "layout(location = 0) in vec3 aPosition;\n"
        "uniform mat4 u_Model;\n"
        "uniform mat4 u_LightSpaceMatrix;\n"
        "void main()\n"
        "{\n"
        "    gl_Position = u_LightSpaceMatrix * u_Model * vec4(aPosition, 1.0);\n"
        "}\n";

    const char *DepthFragment =
        "#version 330 core\n"
        "void main()\n"
        "{\n"
        "}\n";

    bool bShaderOk = ShadowDepthShader.InitializeFromSource(DepthVertex, DepthFragment);

    return bStatusOk && bShaderOk;
}

void DRenderer::RenderShadowPass()
{
    GLint PreviousViewport[4] = {};
    glGetIntegerv(GL_VIEWPORT, PreviousViewport);

    glViewport(0, 0, ShadowMapResolution, ShadowMapResolution);
    glBindFramebuffer(GL_FRAMEBUFFER, ShadowMapFBO);
    glClear(GL_DEPTH_BUFFER_BIT);

    // Disable culling for shadow pass to keep thin walls casting shadows regardless of winding
    glDisable(GL_CULL_FACE);
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f, 2.0f);

    ShadowDepthShader.Use();
    ShadowDepthShader.SetMat4("u_LightSpaceMatrix", LightSpaceMatrix.Data());

    for (size_t Index = 0; Index < RenderQueue.size(); ++Index)
    {
        const FRenderElement &Element = RenderQueue[Index];
        if (!Element.bCastShadow || Element.Mesh == 0)
        {
            continue;
        }

        ShadowDepthShader.SetMat4("u_Model", Element.WorldMatrix.Data());
        Element.Mesh->Draw();
    }

    glDisable(GL_POLYGON_OFFSET_FILL);
    glDisable(GL_CULL_FACE);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(PreviousViewport[0], PreviousViewport[1], PreviousViewport[2], PreviousViewport[3]);
}

void DRenderer::UpdateLightSpaceMatrix()
{
    FVector3 LightDir = FVector3::Normalize(DirectionalLight.Direction);
    FVector3 LightPos(-LightDir.X * 20.0f, -LightDir.Y * 20.0f, -LightDir.Z * 20.0f);
    FVector3 Target(0.0f, 0.0f, 0.0f);
    FVector3 Up(0.0f, 1.0f, 0.0f);

    FMatrix4 LightView = FMatrix4::LookAt(LightPos, Target, Up);
    FMatrix4 LightProjection = FMatrix4::Orthographic(-20.0f, 20.0f, -20.0f, 20.0f, 0.1f, 50.0f);

    LightSpaceMatrix = LightProjection * LightView;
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

void DRenderer::ApplyMaterial(const DMaterial *Material, DShaderProgram *Shader)
{
    if (Material == 0 || Shader == 0)
    {
        return;
    }

    Shader->SetVec3("u_BaseColor", Material->BaseColor.X, Material->BaseColor.Y, Material->BaseColor.Z);
    Shader->SetVec2("u_Tiling", Material->TilingU, Material->TilingV);

    int bHasTexture = (Material->BaseTexture != 0 && Material->bUseTexture) ? 1 : 0;
    Shader->SetInt("u_UseTexture", bHasTexture);
    Shader->SetInt("u_Texture", 0);

    if (Material->BaseTexture != 0 && Material->bUseTexture)
    {
        Material->BaseTexture->Bind(0);
    }
}

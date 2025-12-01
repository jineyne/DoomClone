#include "graphics/Renderer.h"

#include <glad/glad.h>
#include <cstdio>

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
    , PointShadowResolution(512)
    , SpotShadowResolution(1024)
    , ShadowDepthShader()
    , PointShadowShader()
    , SpotShadowShader()
    , DefaultMaterial()
{
    InitializeShadowResourcePools();
    InitializeShadowResources();
    InitializePointShadowResources();
    InitializeSpotShadowResources();
}

DRenderer::~DRenderer()
{
    for (size_t Index = 0; Index < PointShadowResources.size(); ++Index)
    {
        FPointShadowResource &Resource = PointShadowResources[Index];
        if (Resource.DepthCube != 0)
        {
            glDeleteTextures(1, &Resource.DepthCube);
            Resource.DepthCube = 0;
        }
        if (Resource.Framebuffer != 0)
        {
            glDeleteFramebuffers(1, &Resource.Framebuffer);
            Resource.Framebuffer = 0;
        }
    }

    for (size_t Index = 0; Index < SpotShadowResources.size(); ++Index)
    {
        FSpotShadowResource &Resource = SpotShadowResources[Index];
        if (Resource.DepthTexture != 0)
        {
            glDeleteTextures(1, &Resource.DepthTexture);
            Resource.DepthTexture = 0;
        }
        if (Resource.Framebuffer != 0)
        {
            glDeleteFramebuffers(1, &Resource.Framebuffer);
            Resource.Framebuffer = 0;
        }
    }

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

void DRenderer::ClearLights()
{
    PointLights.clear();
    SpotLights.clear();
    ResetShadowSlots();
}

bool DRenderer::AddPointLight(const FPointLight &InLight)
{
    if (static_cast<int>(PointLights.size()) >= MAX_POINT_LIGHTS)
    {
        return false;
    }

    FPointLight Light = InLight;
    Light.ShadowIndex = -1;

    if (Light.bCastShadow)
    {
        int Slot = AllocatePointShadowSlot(static_cast<int>(PointLights.size()));
        if (Slot >= 0)
        {
            Light.ShadowIndex = Slot;
        }
        else
        {
            Light.bCastShadow = false;
        }
    }

    PointLights.push_back(Light);
    return true;
}

bool DRenderer::AddSpotLight(const FSpotLight &InLight)
{
    if (static_cast<int>(SpotLights.size()) >= MAX_SPOT_LIGHTS)
    {
        return false;
    }

    FSpotLight Light = InLight;
    Light.ShadowIndex = -1;

    if (Light.bCastShadow)
    {
        int Slot = AllocateSpotShadowSlot(static_cast<int>(SpotLights.size()));
        if (Slot >= 0)
        {
            Light.ShadowIndex = Slot;
        }
        else
        {
            Light.bCastShadow = false;
        }
    }

    SpotLights.push_back(Light);
    return true;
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

bool DRenderer::InitializePointShadowResources()
{
    for (size_t Index = 0; Index < PointShadowResources.size(); ++Index)
    {
        FPointShadowResource &Resource = PointShadowResources[Index];

        glGenFramebuffers(1, &Resource.Framebuffer);
        glGenTextures(1, &Resource.DepthCube);

        glBindTexture(GL_TEXTURE_CUBE_MAP, Resource.DepthCube);
        for (int Face = 0; Face < 6; ++Face)
        {
            glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + Face, 0, GL_DEPTH_COMPONENT,
                         Resource.Resolution, Resource.Resolution, 0, GL_DEPTH_COMPONENT, GL_FLOAT, 0);
        }
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

        glBindFramebuffer(GL_FRAMEBUFFER, Resource.Framebuffer);
        glFramebufferTexture(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, Resource.DepthCube, 0);
        glDrawBuffer(GL_NONE);
        glReadBuffer(GL_NONE);

        bool bStatusOk = (glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        if (!bStatusOk)
        {
            return false;
        }

        float Aspect = 1.0f;
        float NearPlane = 0.1f;
        float FarPlane = 50.0f;
        float Fov = 3.1415926535f / 2.0f;
        Resource.Projection = FMatrix4::Perspective(Fov, Aspect, NearPlane, FarPlane);
    }

    const char *PointDepthVertex =
        "#version 330 core\n"
        "layout (location = 0) in vec3 aPosition;\n"
        "uniform mat4 u_Model;\n"
        "void main()\n"
        "{\n"
        "    gl_Position = u_Model * vec4(aPosition, 1.0);\n"
        "}\n";

    const char *PointDepthGeometry =
        "#version 330 core\n"
        "layout (triangles) in;\n"
        "layout (triangle_strip, max_vertices = 18) out;\n"
        "uniform mat4 u_ShadowMatrices[6];\n"
        "out vec4 gFragPos;\n"
        "void main()\n"
        "{\n"
        "    for (int face = 0; face < 6; ++face)\n"
        "    {\n"
        "        gl_Layer = face;\n"
        "        for (int i = 0; i < 3; ++i)\n"
        "        {\n"
        "            gFragPos = gl_in[i].gl_Position;\n"
        "            gl_Position = u_ShadowMatrices[face] * gFragPos;\n"
        "            EmitVertex();\n"
        "        }\n"
        "        EndPrimitive();\n"
        "    }\n"
        "}\n";

    const char *PointDepthFragment =
        "#version 330 core\n"
        "in vec4 gFragPos;\n"
        "uniform vec3 u_LightPos;\n"
        "uniform float u_FarPlane;\n"
        "void main()\n"
        "{\n"
        "    float Dist = length(gFragPos.xyz - u_LightPos);\n"
        "    gl_FragDepth = Dist / u_FarPlane;\n"
        "}\n";

    return PointShadowShader.InitializeFromSource(PointDepthVertex, PointDepthFragment, PointDepthGeometry);
}

bool DRenderer::InitializeSpotShadowResources()
{
    for (size_t Index = 0; Index < SpotShadowResources.size(); ++Index)
    {
        FSpotShadowResource &Resource = SpotShadowResources[Index];

        glGenFramebuffers(1, &Resource.Framebuffer);
        glGenTextures(1, &Resource.DepthTexture);

        glBindTexture(GL_TEXTURE_2D, Resource.DepthTexture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, Resource.Resolution, Resource.Resolution, 0, GL_DEPTH_COMPONENT, GL_FLOAT, 0);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

        glBindFramebuffer(GL_FRAMEBUFFER, Resource.Framebuffer);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, Resource.DepthTexture, 0);
        glDrawBuffer(GL_NONE);
        glReadBuffer(GL_NONE);

        bool bStatusOk = (glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        if (!bStatusOk)
        {
            return false;
        }

        Resource.LightSpaceMatrix = FMatrix4::Identity();
    }

    const char *SpotDepthVertex =
        "#version 330 core\n"
        "layout(location = 0) in vec3 aPosition;\n"
        "uniform mat4 u_Model;\n"
        "uniform mat4 u_LightSpaceMatrix;\n"
        "void main()\n"
        "{\n"
        "    gl_Position = u_LightSpaceMatrix * u_Model * vec4(aPosition, 1.0);\n"
        "}\n";

    const char *SpotDepthFragment =
        "#version 330 core\n"
        "void main()\n"
        "{\n"
        "}\n";

    return SpotShadowShader.InitializeFromSource(SpotDepthVertex, SpotDepthFragment);
}
void DRenderer::InitializeShadowResourcePools()
{
    PointShadowResources.clear();
    SpotShadowResources.clear();

    PointShadowResources.resize(MAX_POINT_SHADOWS);
    for (size_t Index = 0; Index < PointShadowResources.size(); ++Index)
    {
        PointShadowResources[Index].Resolution = PointShadowResolution;
        PointShadowResources[Index].Projection = FMatrix4::Identity();
        PointShadowResources[Index].bInUse = false;
        PointShadowResources[Index].LightIndex = -1;
    }

    SpotShadowResources.resize(MAX_SPOT_SHADOWS);
    for (size_t Index = 0; Index < SpotShadowResources.size(); ++Index)
    {
        SpotShadowResources[Index].Resolution = SpotShadowResolution;
        SpotShadowResources[Index].LightSpaceMatrix = FMatrix4::Identity();
        SpotShadowResources[Index].bInUse = false;
        SpotShadowResources[Index].LightIndex = -1;
    }
}

int DRenderer::AllocatePointShadowSlot(int LightIndex)
{
    for (size_t Index = 0; Index < PointShadowResources.size(); ++Index)
    {
        if (!PointShadowResources[Index].bInUse)
        {
            PointShadowResources[Index].bInUse = true;
            PointShadowResources[Index].LightIndex = LightIndex;
            return static_cast<int>(Index);
        }
    }

    return -1;
}

int DRenderer::AllocateSpotShadowSlot(int LightIndex)
{
    for (size_t Index = 0; Index < SpotShadowResources.size(); ++Index)
    {
        if (!SpotShadowResources[Index].bInUse)
        {
            SpotShadowResources[Index].bInUse = true;
            SpotShadowResources[Index].LightIndex = LightIndex;
            return static_cast<int>(Index);
        }
    }

    return -1;
}

void DRenderer::ResetShadowSlots()
{
    for (size_t Index = 0; Index < PointShadowResources.size(); ++Index)
    {
        PointShadowResources[Index].bInUse = false;
        PointShadowResources[Index].LightIndex = -1;
    }

    for (size_t Index = 0; Index < SpotShadowResources.size(); ++Index)
    {
        SpotShadowResources[Index].bInUse = false;
        SpotShadowResources[Index].LightIndex = -1;
    }
}

void DRenderer::RenderShadowPass()
{
    GLint PreviousViewport[4] = {};
    glGetIntegerv(GL_VIEWPORT, PreviousViewport);

    // Directional shadow pass
    glViewport(0, 0, ShadowMapResolution, ShadowMapResolution);
    glBindFramebuffer(GL_FRAMEBUFFER, ShadowMapFBO);
    glClear(GL_DEPTH_BUFFER_BIT);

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

    // Point light shadow passes
    const float PI = 3.1415926535f;
    for (size_t LightIdx = 0; LightIdx < PointLights.size(); ++LightIdx)
    {
        const FPointLight &Light = PointLights[LightIdx];
        if (!Light.bCastShadow || Light.ShadowIndex < 0 || Light.ShadowIndex >= MAX_POINT_SHADOWS)
        {
            continue;
        }

        if (LightIdx >= PointShadowResources.size())
        {
            continue;
        }

        FPointShadowResource &Resource = PointShadowResources[static_cast<size_t>(Light.ShadowIndex)];
        if (!Resource.bInUse)
        {
            continue;
        }

        float FarPlane = Light.Range > 0.1f ? Light.Range : 50.0f;
        float NearPlane = 0.1f;
        Resource.Projection = FMatrix4::Perspective(PI * 0.5f, 1.0f, NearPlane, FarPlane);

        FVector3 LightPos = Light.Position;

        FMatrix4 ShadowMatrices[6];
        FMatrix4 View;

        View = FMatrix4::LookAt(LightPos, FVector3(LightPos.X + 1.0f, LightPos.Y, LightPos.Z), FVector3(0.0f, -1.0f, 0.0f));
        ShadowMatrices[0] = Resource.Projection * View;

        View = FMatrix4::LookAt(LightPos, FVector3(LightPos.X - 1.0f, LightPos.Y, LightPos.Z), FVector3(0.0f, -1.0f, 0.0f));
        ShadowMatrices[1] = Resource.Projection * View;

        View = FMatrix4::LookAt(LightPos, FVector3(LightPos.X, LightPos.Y + 1.0f, LightPos.Z), FVector3(0.0f, 0.0f, 1.0f));
        ShadowMatrices[2] = Resource.Projection * View;

        View = FMatrix4::LookAt(LightPos, FVector3(LightPos.X, LightPos.Y - 1.0f, LightPos.Z), FVector3(0.0f, 0.0f, -1.0f));
        ShadowMatrices[3] = Resource.Projection * View;

        View = FMatrix4::LookAt(LightPos, FVector3(LightPos.X, LightPos.Y, LightPos.Z + 1.0f), FVector3(0.0f, -1.0f, 0.0f));
        ShadowMatrices[4] = Resource.Projection * View;

        View = FMatrix4::LookAt(LightPos, FVector3(LightPos.X, LightPos.Y, LightPos.Z - 1.0f), FVector3(0.0f, -1.0f, 0.0f));
        ShadowMatrices[5] = Resource.Projection * View;

        glViewport(0, 0, Resource.Resolution, Resource.Resolution);
        glBindFramebuffer(GL_FRAMEBUFFER, Resource.Framebuffer);
        glClear(GL_DEPTH_BUFFER_BIT);

        glDisable(GL_CULL_FACE);
        glEnable(GL_POLYGON_OFFSET_FILL);
        glPolygonOffset(1.0f, 2.0f);

        PointShadowShader.Use();
        for (int Face = 0; Face < 6; ++Face)
        {
            char Name[32];
            std::snprintf(Name, sizeof(Name), "u_ShadowMatrices[%d]", Face);
            Name[sizeof(Name) - 1] = '\0';
            PointShadowShader.SetMat4(Name, ShadowMatrices[Face].Data());
        }
        PointShadowShader.SetVec3("u_LightPos", LightPos.X, LightPos.Y, LightPos.Z);
        PointShadowShader.SetFloat("u_FarPlane", FarPlane);

        for (size_t Index = 0; Index < RenderQueue.size(); ++Index)
        {
            const FRenderElement &Element = RenderQueue[Index];
            if (!Element.bCastShadow || Element.Mesh == 0)
            {
                continue;
            }

            PointShadowShader.SetMat4("u_Model", Element.WorldMatrix.Data());
            Element.Mesh->Draw();
        }

        glDisable(GL_POLYGON_OFFSET_FILL);
        glDisable(GL_CULL_FACE);

        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    // Spot light shadow passes
    for (size_t LightIdx = 0; LightIdx < SpotLights.size(); ++LightIdx)
    {
        const FSpotLight &Light = SpotLights[LightIdx];
        if (!Light.bCastShadow || Light.ShadowIndex < 0 || Light.ShadowIndex >= MAX_SPOT_SHADOWS)
        {
            continue;
        }

        if (static_cast<size_t>(Light.ShadowIndex) >= SpotShadowResources.size())
        {
            continue;
        }

        FSpotShadowResource &Resource = SpotShadowResources[static_cast<size_t>(Light.ShadowIndex)];
        if (!Resource.bInUse)
        {
            continue;
        }

        float NearPlane = 0.1f;
        float FarPlane = Light.Range > 0.1f ? Light.Range : 50.0f;

        const float PI = 3.1415926535f;
        float FovRadians = std::acos(Light.OuterCos) * 2.0f;
        if (FovRadians <= 0.0f || FovRadians > PI - 0.1f)
        {
            FovRadians = PI * 0.75f;
        }

        FVector3 Dir = FVector3::Normalize(Light.Direction);
        FVector3 UpCandidate(0.0f, 1.0f, 0.0f);
        if (std::fabs(Dir.X * UpCandidate.X + Dir.Y * UpCandidate.Y + Dir.Z * UpCandidate.Z) > 0.9f)
        {
            UpCandidate = FVector3(0.0f, 0.0f, 1.0f);
        }

        FMatrix4 View = FMatrix4::LookAt(Light.Position, FVector3(Light.Position.X + Dir.X, Light.Position.Y + Dir.Y, Light.Position.Z + Dir.Z), UpCandidate);
        FMatrix4 Projection = FMatrix4::Perspective(FovRadians, 1.0f, NearPlane, FarPlane);
        Resource.LightSpaceMatrix = Projection * View;

        glViewport(0, 0, Resource.Resolution, Resource.Resolution);
        glBindFramebuffer(GL_FRAMEBUFFER, Resource.Framebuffer);
        glClear(GL_DEPTH_BUFFER_BIT);

        glDisable(GL_CULL_FACE);
        glEnable(GL_POLYGON_OFFSET_FILL);
        glPolygonOffset(1.0f, 2.0f);

        SpotShadowShader.Use();
        SpotShadowShader.SetMat4("u_LightSpaceMatrix", Resource.LightSpaceMatrix.Data());

        for (size_t Index = 0; Index < RenderQueue.size(); ++Index)
        {
            const FRenderElement &Element = RenderQueue[Index];
            if (!Element.bCastShadow || Element.Mesh == 0)
            {
                continue;
            }

            SpotShadowShader.SetMat4("u_Model", Element.WorldMatrix.Data());
            Element.Mesh->Draw();
        }

        glDisable(GL_POLYGON_OFFSET_FILL);
        glDisable(GL_CULL_FACE);

        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    // Restore viewport after shadow passes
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

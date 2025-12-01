#pragma once

#include <vector>

#include "math/Matrix.h"
#include "graphics/RenderElement.h"
#include "graphics/Material.h"
#include "graphics/ShaderProgram.h"
#include "math/Vector.h"

static const int MAX_POINT_LIGHTS = 8;
static const int MAX_SPOT_LIGHTS = 4;
static const int MAX_POINT_SHADOWS = 2;
static const int MAX_SPOT_SHADOWS = 2;

struct FDirectionalLight
{
    FVector3 Direction;
    FVector3 Color;
    float Intensity;

    FDirectionalLight()
        : Direction(0.0f, -1.0f, 0.0f)
        , Color(1.0f, 1.0f, 1.0f)
        , Intensity(1.0f)
    {
    }
};

struct FPointLight
{
    FVector3 Position;
    FVector3 Color;
    float Intensity;
    float Range;
    bool bCastShadow;
    int ShadowIndex;

    FPointLight()
        : Position(0.0f, 0.0f, 0.0f)
        , Color(1.0f, 1.0f, 1.0f)
        , Intensity(1.0f)
        , Range(10.0f)
        , bCastShadow(false)
        , ShadowIndex(-1)
    {
    }
};

struct FSpotLight
{
    FVector3 Position;
    FVector3 Direction;
    FVector3 Color;
    float Intensity;
    float Range;
    float InnerCos;
    float OuterCos;
    bool bCastShadow;
    int ShadowIndex;

    FSpotLight()
        : Position(0.0f, 0.0f, 0.0f)
        , Direction(0.0f, -1.0f, 0.0f)
        , Color(1.0f, 1.0f, 1.0f)
        , Intensity(1.0f)
        , Range(12.0f)
        , InnerCos(0.95f)
        , OuterCos(0.85f)
        , bCastShadow(false)
        , ShadowIndex(-1)
    {
    }
};

struct FPointShadowResource
{
    unsigned int Framebuffer;
    unsigned int DepthCube;
    int Resolution;
    FMatrix4 Projection;
    bool bInUse;
    int LightIndex;

    FPointShadowResource()
        : Framebuffer(0)
        , DepthCube(0)
        , Resolution(512)
        , Projection(FMatrix4::Identity())
        , bInUse(false)
        , LightIndex(-1)
    {
    }
};

struct FSpotShadowResource
{
    unsigned int Framebuffer;
    unsigned int DepthTexture;
    int Resolution;
    FMatrix4 LightSpaceMatrix;
    bool bInUse;
    int LightIndex;

    FSpotShadowResource()
        : Framebuffer(0)
        , DepthTexture(0)
        , Resolution(1024)
        , LightSpaceMatrix(FMatrix4::Identity())
        , bInUse(false)
        , LightIndex(-1)
    {
    }
};

class DRenderer
{
private:
    std::vector<FRenderElement> RenderQueue;
    FMatrix4 ViewProjection;
    FVector3 CameraPosition;
    FDirectionalLight DirectionalLight;
    FMatrix4 LightSpaceMatrix;
    std::vector<FPointLight> PointLights;
    std::vector<FSpotLight> SpotLights;

    unsigned int ShadowMapFBO;
    unsigned int ShadowMapTexture;
    int ShadowMapResolution;
    float ShadowBias;
    float ShadowFilterRadius;
    float ShadowSlopeBias;
    bool bShadowsEnabled;
    int PointShadowResolution;
    int SpotShadowResolution;
    std::vector<FPointShadowResource> PointShadowResources;
    std::vector<FSpotShadowResource> SpotShadowResources;

    DShaderProgram ShadowDepthShader;
    DShaderProgram PointShadowShader;
    DShaderProgram SpotShadowShader;
    DMaterial DefaultMaterial;

public:
    DRenderer();
    ~DRenderer();

public:
    void Submit(const FRenderElement &Element);
    void SetViewProjection(const FMatrix4 &InViewProjection);
    void SetCameraPosition(const FVector3 &InCameraPosition);
    void SetDirectionalLight(const FDirectionalLight &InLight);
    void ClearLights();
    bool AddPointLight(const FPointLight &InLight);
    bool AddSpotLight(const FSpotLight &InLight);
    void SetShadowParameters(float InBias, float InFilterRadius);
    void SetShadowSlopeBias(float InSlopeBias);
    void SetShadowsEnabled(bool bEnabled);
    void RenderAll();

private:
    bool InitializeShadowResources();
    bool InitializePointShadowResources();
    bool InitializeSpotShadowResources();
    void InitializeShadowResourcePools();
    void RenderShadowPass();
    int AllocatePointShadowSlot(int LightIndex);
    int AllocateSpotShadowSlot(int LightIndex);
    void ResetShadowSlots();
    void UpdateLightSpaceMatrix();
    void ApplyRenderState(const FRenderElement &Element);
    void ApplyMaterial(const DMaterial *Material, DShaderProgram *Shader);
};

#pragma once

#include <vector>

#include "math/Matrix.h"
#include "graphics/RenderElement.h"
#include "graphics/Material.h"
#include "graphics/ShaderProgram.h"
#include "math/Vector.h"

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

class DRenderer
{
private:
    std::vector<FRenderElement> RenderQueue;
    FMatrix4 ViewProjection;
    FVector3 CameraPosition;
    FDirectionalLight DirectionalLight;
    FMatrix4 LightSpaceMatrix;

    unsigned int ShadowMapFBO;
    unsigned int ShadowMapTexture;
    int ShadowMapResolution;
    float ShadowBias;
    float ShadowFilterRadius;
    float ShadowSlopeBias;
    bool bShadowsEnabled;

    DShaderProgram ShadowDepthShader;
    DMaterial DefaultMaterial;

public:
    DRenderer();
    ~DRenderer();

public:
    void Submit(const FRenderElement &Element);
    void SetViewProjection(const FMatrix4 &InViewProjection);
    void SetCameraPosition(const FVector3 &InCameraPosition);
    void SetDirectionalLight(const FDirectionalLight &InLight);
    void SetShadowParameters(float InBias, float InFilterRadius);
    void SetShadowSlopeBias(float InSlopeBias);
    void SetShadowsEnabled(bool bEnabled);
    void RenderAll();

private:
    bool InitializeShadowResources();
    void RenderShadowPass();
    void UpdateLightSpaceMatrix();
    void ApplyRenderState(const FRenderElement &Element);
    void ApplyMaterial(const DMaterial *Material, DShaderProgram *Shader);
};

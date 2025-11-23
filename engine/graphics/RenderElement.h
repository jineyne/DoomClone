#pragma once

#include "math/Matrix.h"

class DMesh;
class DTexture;
class DShaderProgram;

struct FRenderElement
{
public:
    DMesh *Mesh;
    DTexture *Texture;
    DShaderProgram *Shader;

    FMatrix4 WorldMatrix;

    bool bDepthTest;
    bool bTransparent;
    float TilingU;
    float TilingV;

public:
    FRenderElement()
        : Mesh(0)
        , Texture(0)
        , Shader(0)
        , WorldMatrix(FMatrix4::Identity())
        , bDepthTest(true)
        , bTransparent(false)
        , TilingU(1.0f)
        , TilingV(1.0f)
    {
    }
};

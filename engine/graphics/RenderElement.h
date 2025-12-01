#pragma once

#include "math/Matrix.h"

class DMesh;
class DShaderProgram;
class DMaterial;

struct FRenderElement
{
public:
    DMesh *Mesh;
    DMaterial *Material;
    DShaderProgram *Shader;

    FMatrix4 WorldMatrix;

    bool bDepthTest;
    bool bTransparent;
    bool bCastShadow;

public:
    FRenderElement()
        : Mesh(0)
        , Material(0)
        , Shader(0)
        , WorldMatrix(FMatrix4::Identity())
        , bDepthTest(true)
        , bTransparent(false)
        , bCastShadow(true)
    {
    }
};

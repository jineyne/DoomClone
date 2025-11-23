#pragma once

#include <vector>

#include "math/Matrix.h"
#include "graphics/RenderElement.h"

class DRenderer
{
public:
    DRenderer();
    ~DRenderer();

public:
    void Submit(const FRenderElement &Element);

public:
    void SetViewProjection(const FMatrix4 &InViewProjection);
    void RenderAll();

private:
    void ApplyRenderState(const FRenderElement &Element);

private:
    std::vector<FRenderElement> RenderQueue;
    FMatrix4 ViewProjection;
};


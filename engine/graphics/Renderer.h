#pragma once

#include <vector>

#include "math/Matrix.h"
#include "graphics/RenderElement.h"

class DRenderer
{
private:
    std::vector<FRenderElement> RenderQueue;
    FMatrix4 ViewProjection;

public:
    DRenderer();
    ~DRenderer();

public:
    void Submit(const FRenderElement &Element);
    void SetViewProjection(const FMatrix4 &InViewProjection);
    void RenderAll();

private:
    void ApplyRenderState(const FRenderElement &Element);
};

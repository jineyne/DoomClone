#pragma once

#include "math/Vector.h"

class DTexture;

class DMaterial
{
public:
    DTexture *BaseTexture;
    FVector3 BaseColor;
    float TilingU;
    float TilingV;
    float SpecularStrength;
    float Shininess;
    bool bUseTexture;

public:
    DMaterial();
};

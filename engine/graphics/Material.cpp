#include "graphics/Material.h"

#include "graphics/Texture.h"

DMaterial::DMaterial()
    : BaseTexture(0)
    , BaseColor(1.0f, 1.0f, 1.0f)
    , TilingU(1.0f)
    , TilingV(1.0f)
    , SpecularStrength(0.5f)
    , Shininess(16.0f)
    , bUseTexture(true)
{
}

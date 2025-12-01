#include "graphics/Texture.h"

#include <glad/glad.h>

#include "core/Log.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

DTexture::DTexture()
    : Handle(0)
{
}

DTexture::~DTexture()
{
    if (Handle != 0)
    {
        glDeleteTextures(1, &Handle);
        Handle = 0;
    }
}

bool DTexture::LoadFromFile(const char *Path)
{
    if (Path == 0)
    {
        return false;
    }

    int Width = 0;
    int Height = 0;
    int Channels = 0;

    unsigned char *Pixels = stbi_load(Path, &Width, &Height, &Channels, 0);
    if (Pixels == 0)
    {
        DLog::Info("Failed to load texture.");
        return false;
    }

    if (Handle == 0)
    {
        glGenTextures(1, &Handle);
    }

    glBindTexture(GL_TEXTURE_2D, Handle);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    unsigned int Format = GL_RGB;
    if (Channels == 4)
    {
        Format = GL_RGBA;
    }

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        static_cast<int>(Format),
        Width,
        Height,
        0,
        Format,
        GL_UNSIGNED_BYTE,
        Pixels);
    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(Pixels);

    return true;
}

bool DTexture::CreateBlank(int Width, int Height, int Channels)
{
    if (Width <= 0 || Height <= 0)
    {
        return false;
    }

    if (Channels != 3 && Channels != 4)
    {
        Channels = 4;
    }

    if (Handle == 0)
    {
        glGenTextures(1, &Handle);
    }

    glBindTexture(GL_TEXTURE_2D, Handle);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    unsigned int Format = (Channels == 4) ? GL_RGBA : GL_RGB;

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        static_cast<int>(Format),
        Width,
        Height,
        0,
        Format,
        GL_UNSIGNED_BYTE,
        0);

    return true;
}

bool DTexture::UpdateRegion(int X, int Y, int Width, int Height, const unsigned char *Pixels, int Channels)
{
    if (Handle == 0 || Pixels == 0 || Width <= 0 || Height <= 0)
    {
        return false;
    }

    glBindTexture(GL_TEXTURE_2D, Handle);

    unsigned int Format = (Channels == 4) ? GL_RGBA : GL_RGB;

    glTexSubImage2D(
        GL_TEXTURE_2D,
        0,
        X,
        Y,
        Width,
        Height,
        Format,
        GL_UNSIGNED_BYTE,
        Pixels);

    return true;
}

void DTexture::Bind(unsigned int TextureUnit) const
{
    if (Handle == 0)
    {
        return;
    }

    glActiveTexture(GL_TEXTURE0 + TextureUnit);
    glBindTexture(GL_TEXTURE_2D, Handle);
}

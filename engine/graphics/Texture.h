#pragma once

class DTexture
{
private:
    unsigned int Handle;

public:
    DTexture();
    ~DTexture();

public:
    bool LoadFromFile(const char *Path);
    bool CreateBlank(int Width, int Height, int Channels = 4);
    bool UpdateRegion(int X, int Y, int Width, int Height, const unsigned char *Pixels, int Channels);
    void Bind(unsigned int TextureUnit = 0) const;
};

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
    void Bind(unsigned int TextureUnit = 0) const;
};

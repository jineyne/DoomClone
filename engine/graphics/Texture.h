#pragma once

class DTexture
{
public:
    DTexture();
    ~DTexture();

public:
    bool LoadFromFile(const char *Path);

public:
    void Bind(unsigned int TextureUnit = 0) const;

private:
    unsigned int Handle;
};


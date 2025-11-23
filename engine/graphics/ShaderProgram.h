#pragma once

class DShaderProgram
{
public:
    DShaderProgram();
    ~DShaderProgram();

public:
    bool InitializeFromSource(const char *VertexSource, const char *FragmentSource);

public:
    void Use() const;

public:
    void SetMat4(const char *Name, const float *Value) const;
    void SetInt(const char *Name, int Value) const;

private:
    unsigned int CreateShader(unsigned int Type, const char *Source);

private:
    unsigned int ProgramHandle;
};


#pragma once

class DShaderProgram
{
private:
    unsigned int ProgramHandle;

public:
    DShaderProgram();
    ~DShaderProgram();

public:
    bool InitializeFromSource(const char *VertexSource, const char *FragmentSource);
    void Use() const;
    void SetMat4(const char *Name, const float *Value) const;
    void SetInt(const char *Name, int Value) const;

private:
    unsigned int CreateShader(unsigned int Type, const char *Source);
};

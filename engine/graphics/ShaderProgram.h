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
    bool InitializeFromSource(const char *VertexSource, const char *FragmentSource, const char *GeometrySource);
    void Use() const;
    void SetMat4(const char *Name, const float *Value) const;
    void SetInt(const char *Name, int Value) const;
    void SetFloat(const char *Name, float Value) const;
    void SetVec3(const char *Name, float X, float Y, float Z) const;
    void SetVec2(const char *Name, float X, float Y) const;

private:
    unsigned int CreateShader(unsigned int Type, const char *Source);
};

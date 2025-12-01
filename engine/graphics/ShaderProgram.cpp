#include "graphics/ShaderProgram.h"

#include <glad/glad.h>

#include "core/Log.h"

DShaderProgram::DShaderProgram()
    : ProgramHandle(0)
{
}

DShaderProgram::~DShaderProgram()
{
    if (ProgramHandle != 0)
    {
        glDeleteProgram(ProgramHandle);
        ProgramHandle = 0;
    }
}

bool DShaderProgram::InitializeFromSource(const char *VertexSource, const char *FragmentSource)
{
    unsigned int VertexShader = CreateShader(GL_VERTEX_SHADER, VertexSource);
    if (VertexShader == 0)
    {
        return false;
    }

    unsigned int FragmentShader = CreateShader(GL_FRAGMENT_SHADER, FragmentSource);
    if (FragmentShader == 0)
    {
        glDeleteShader(VertexShader);
        return false;
    }

    unsigned int Program = glCreateProgram();
    glAttachShader(Program, VertexShader);
    glAttachShader(Program, FragmentShader);
    glLinkProgram(Program);

    int LinkStatus = 0;
    glGetProgramiv(Program, GL_LINK_STATUS, &LinkStatus);
    if (LinkStatus == 0)
    {
        char InfoLog[512] = {};
        glGetProgramInfoLog(Program, sizeof(InfoLog), 0, InfoLog);
        DLog::Info("Shader program link failed.");

        glDeleteShader(VertexShader);
        glDeleteShader(FragmentShader);
        glDeleteProgram(Program);

        return false;
    }

    glDeleteShader(VertexShader);
    glDeleteShader(FragmentShader);

    ProgramHandle = Program;

    return true;
}

bool DShaderProgram::InitializeFromSource(const char *VertexSource, const char *FragmentSource, const char *GeometrySource)
{
    if (GeometrySource == 0)
    {
        return InitializeFromSource(VertexSource, FragmentSource);
    }

    unsigned int VertexShader = CreateShader(GL_VERTEX_SHADER, VertexSource);
    if (VertexShader == 0)
    {
        return false;
    }

    unsigned int FragmentShader = CreateShader(GL_FRAGMENT_SHADER, FragmentSource);
    if (FragmentShader == 0)
    {
        glDeleteShader(VertexShader);
        return false;
    }

    unsigned int GeometryShader = CreateShader(GL_GEOMETRY_SHADER, GeometrySource);
    if (GeometryShader == 0)
    {
        glDeleteShader(VertexShader);
        glDeleteShader(FragmentShader);
        return false;
    }

    unsigned int Program = glCreateProgram();
    glAttachShader(Program, VertexShader);
    glAttachShader(Program, FragmentShader);
    glAttachShader(Program, GeometryShader);
    glLinkProgram(Program);

    int LinkStatus = 0;
    glGetProgramiv(Program, GL_LINK_STATUS, &LinkStatus);
    if (LinkStatus == 0)
    {
        char InfoLog[512] = {};
        glGetProgramInfoLog(Program, sizeof(InfoLog), 0, InfoLog);
        DLog::Info("Shader program link failed.");

        glDeleteShader(VertexShader);
        glDeleteShader(FragmentShader);
        glDeleteShader(GeometryShader);
        glDeleteProgram(Program);

        return false;
    }

    glDeleteShader(VertexShader);
    glDeleteShader(FragmentShader);
    glDeleteShader(GeometryShader);

    ProgramHandle = Program;

    return true;
}

void DShaderProgram::Use() const
{
    if (ProgramHandle != 0)
    {
        glUseProgram(ProgramHandle);
    }
}

void DShaderProgram::SetMat4(const char *Name, const float *Value) const
{
    if (ProgramHandle == 0 || Name == 0 || Value == 0)
    {
        return;
    }

    int Location = glGetUniformLocation(ProgramHandle, Name);
    if (Location == -1)
    {
        return;
    }

    glUniformMatrix4fv(Location, 1, GL_FALSE, Value);
}

void DShaderProgram::SetInt(const char *Name, int Value) const
{
    if (ProgramHandle == 0 || Name == 0)
    {
        return;
    }

    int Location = glGetUniformLocation(ProgramHandle, Name);
    if (Location == -1)
    {
        return;
    }

    glUniform1i(Location, Value);
}

void DShaderProgram::SetFloat(const char *Name, float Value) const
{
    if (ProgramHandle == 0 || Name == 0)
    {
        return;
    }

    int Location = glGetUniformLocation(ProgramHandle, Name);
    if (Location == -1)
    {
        return;
    }

    glUniform1f(Location, Value);
}

void DShaderProgram::SetVec3(const char *Name, float X, float Y, float Z) const
{
    if (ProgramHandle == 0 || Name == 0)
    {
        return;
    }

    int Location = glGetUniformLocation(ProgramHandle, Name);
    if (Location == -1)
    {
        return;
    }

    glUniform3f(Location, X, Y, Z);
}

void DShaderProgram::SetVec2(const char *Name, float X, float Y) const
{
    if (ProgramHandle == 0 || Name == 0)
    {
        return;
    }

    int Location = glGetUniformLocation(ProgramHandle, Name);
    if (Location == -1)
    {
        return;
    }

    glUniform2f(Location, X, Y);
}

unsigned int DShaderProgram::CreateShader(unsigned int Type, const char *Source)
{
    if (Source == 0)
    {
        return 0;
    }

    unsigned int Shader = glCreateShader(Type);
    glShaderSource(Shader, 1, &Source, 0);
    glCompileShader(Shader);

    int CompileStatus = 0;
    glGetShaderiv(Shader, GL_COMPILE_STATUS, &CompileStatus);
    if (CompileStatus == 0)
    {
        char InfoLog[512] = {};
        glGetShaderInfoLog(Shader, sizeof(InfoLog), 0, InfoLog);
        DLog::Info("Shader compile failed.");

        glDeleteShader(Shader);
        return 0;
    }

    return Shader;
}

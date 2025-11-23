#version 330 core
layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoord;

uniform mat4 u_MVP;
uniform vec2 u_Tiling;

out vec2 vTexCoord;

void main()
{
    vTexCoord = aTexCoord * u_Tiling;
    gl_Position = u_MVP * vec4(aPosition, 1.0);
}

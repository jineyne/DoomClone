#version 330 core
layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoord;

uniform mat4 u_Model;
uniform mat4 u_ViewProjection;
uniform mat4 u_LightSpaceMatrix;
uniform vec2 u_Tiling;

out vec2 vTexCoord;
out vec3 vWorldPos;
out vec3 vNormal;
out vec4 vShadowPos;

void main()
{
    vTexCoord = aTexCoord * u_Tiling;

    vec4 WorldPos = u_Model * vec4(aPosition, 1.0);
    vWorldPos = WorldPos.xyz;

    mat3 NormalMatrix = mat3(transpose(inverse(u_Model)));
    vNormal = normalize(NormalMatrix * aNormal);

    vShadowPos = u_LightSpaceMatrix * WorldPos;

    gl_Position = u_ViewProjection * WorldPos;
}

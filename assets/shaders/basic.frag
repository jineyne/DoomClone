#version 330 core
in vec2 vTexCoord;
in vec3 vWorldPos;
in vec3 vNormal;
in vec4 vShadowPos;

out vec4 FragColor;

uniform sampler2D u_Texture;
uniform sampler2D u_ShadowMap;
uniform vec3 u_BaseColor;
uniform bool u_UseTexture;

uniform vec3 u_LightDirection;
uniform vec3 u_LightColor;
uniform float u_LightIntensity;
uniform vec3 u_ViewPos;

uniform float u_ShadowBias;
uniform float u_ShadowFilterRadius;
uniform vec2 u_ShadowTexelSize;
uniform float u_ShadowSlopeBias;

float ComputeShadow(vec4 ShadowPosition)
{
    vec3 Proj = ShadowPosition.xyz / ShadowPosition.w;
    Proj = Proj * 0.5 + 0.5;

    if (Proj.z > 1.0 || Proj.x < 0.0 || Proj.x > 1.0 || Proj.y < 0.0 || Proj.y > 1.0)
    {
        return 0.0;
    }

    float Shadow = 0.0;
    int Samples = 0;

    vec3 Normal = normalize(vNormal);
    vec3 L = normalize(-u_LightDirection);
    float NdL = max(dot(Normal, L), 0.0);
    float Bias = u_ShadowBias + u_ShadowSlopeBias * (1.0 - NdL);
    float CurrentDepth = Proj.z - Bias;

    for (int x = -1; x <= 1; ++x)
    {
        for (int y = -1; y <= 1; ++y)
        {
            vec2 Offset = vec2(float(x), float(y)) * u_ShadowTexelSize * u_ShadowFilterRadius;
            float ClosestDepth = texture(u_ShadowMap, Proj.xy + Offset).r;
            Shadow += CurrentDepth > ClosestDepth ? 1.0 : 0.0;
            Samples++;
        }
    }

    Shadow /= float(Samples);
    return Shadow;
}

void main()
{
    vec3 Albedo = u_UseTexture ? texture(u_Texture, vTexCoord).rgb : vec3(1.0);
    Albedo *= u_BaseColor;

    vec3 Normal = normalize(vNormal);
    vec3 LightDir = normalize(-u_LightDirection);

    float NdotL = max(dot(Normal, LightDir), 0.0);
    float Shadow = ComputeShadow(vShadowPos);

    vec3 Ambient = 0.1 * Albedo;
    vec3 Diffuse = (1.0 - Shadow) * Albedo * u_LightColor * (NdotL * u_LightIntensity);

    vec3 Color = Ambient + Diffuse;
    FragColor = vec4(Color, 1.0);
}

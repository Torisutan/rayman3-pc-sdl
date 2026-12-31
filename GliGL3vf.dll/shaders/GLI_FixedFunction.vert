// What Direct3D 8 does with a vertex without a program: transformation, lights, fog, texture coordinates

in vec4 a_Position;
in vec3 a_Normal;
in vec4 a_Color;
in vec2 a_TexCoord0;
in vec2 a_TexCoord1;
in vec2 a_TexCoord2;
in vec2 a_TexCoord3;
in vec2 a_TexCoord4;

uniform int u_OnScreen;             // the position is x, y, z and 1/w on the screen
uniform int u_HasColor;
uniform vec4 u_Viewport;            // left, top, width, height
uniform mat4 u_WorldView;
uniform mat4 u_Projection;
uniform mat3 u_Normals;             // inverse and transposed u_WorldView
uniform int u_Normalize;

uniform int u_Lighting;
uniform ivec4 u_ColorSource;        // ambient, diffuse, emissive: 1 colour of the vertex, 0 of the material
uniform vec4 u_MaterialAmbient;
uniform vec4 u_MaterialDiffuse;
uniform vec4 u_MaterialEmissive;
uniform vec4 u_Ambient;
uniform int u_NbLights;
uniform vec4 u_LightDiffuse[8];     // a: kind
uniform vec4 u_LightAmbient[8];     // a: range
uniform vec4 u_LightPosition[8];    // before the camera; w: falloff
uniform vec4 u_LightDirection[8];   // before the camera
uniform vec4 u_LightShape[8];       // constant, with the distance, with its square, cos(phi / 2)
uniform float u_LightTheta[8];      // cos(theta / 2)

uniform ivec4 u_StageCoord[4];      // number of coordinates, 1: from the normal, 1: with the matrix
uniform mat4 u_TextureMatrix[4];

out vec4 v_Color;
out vec2 v_TexCoord[4];
out float v_FogZ;

const int C_Point = 1;
const int C_Spot = 2;

vec2 fn_GetCoord(int i, vec3 stNormal)
{
    vec4 st;

    if (u_StageCoord[i].y != 0)
        st = vec4(stNormal, 1.0);
    else
    {
        int n = u_StageCoord[i].x;
        st = vec4(n == 0 ? a_TexCoord0 : n == 1 ? a_TexCoord1 : n == 2 ? a_TexCoord2 : n == 3 ? a_TexCoord3 : a_TexCoord4, 1.0, 0.0);
    }
    return u_StageCoord[i].z != 0 ? (u_TextureMatrix[i] * st).xy : st.xy;
}

void main()
{
    vec4 stColor = u_HasColor != 0 ? a_Color : vec4(1.0);
    vec3 stNormal = u_Normals * a_Normal;
    int i;

    if (u_Normalize != 0 && dot(stNormal, stNormal) > 0.0)
        stNormal = normalize(stNormal);
    if (u_OnScreen != 0)
    {
        // pixels have their middle at whole numbers there, here at halves
        vec2 st = (a_Position.xy + 0.5 - u_Viewport.xy) / u_Viewport.zw * 2.0 - 1.0;
        float w = a_Position.w != 0.0 ? 1.0 / a_Position.w : 1.0;

        gl_Position = vec4(st * w, (a_Position.z * 2.0 - 1.0) * w, w);
        v_FogZ = -1.0;              // no fog
    }
    else
    {
        vec4 stEye = u_WorldView * vec4(a_Position.xyz, 1.0);
        vec4 stClip = u_Projection * stEye;

        // the first line is the top one; depth goes from 0 to w there, from -w to w here
        gl_Position = vec4(stClip.x + stClip.w / u_Viewport.z, -stClip.y + stClip.w / u_Viewport.w, stClip.z * 2.0 - stClip.w, stClip.w);
        v_FogZ = abs(stEye.z);
        if (u_Lighting != 0)
        {
            vec4 stMaterialAmbient = u_ColorSource.x != 0 ? stColor : u_MaterialAmbient;
            vec4 stMaterialDiffuse = u_ColorSource.y != 0 ? stColor : u_MaterialDiffuse;
            vec4 stMaterialEmissive = u_ColorSource.z != 0 ? stColor : u_MaterialEmissive;
            vec3 stAmbient = u_Ambient.rgb, stDiffuse = vec3(0.0);

            for (i = 0; i < u_NbLights; i++)
            {
                int iKind = int(u_LightDiffuse[i].a);
                vec3 stToLight = -u_LightDirection[i].xyz;
                float fPart = 1.0;

                if (iKind == C_Point || iKind == C_Spot)
                {
                    stToLight = u_LightPosition[i].xyz - stEye.xyz;
                    float fDistance = length(stToLight);

                    if (fDistance > u_LightAmbient[i].a)
                        continue;
                    stToLight = fDistance > 0.0 ? stToLight / fDistance : stToLight;
                    fPart = 1.0 / dot(u_LightShape[i].xyz, vec3(1.0, fDistance, fDistance * fDistance));
                    if (iKind == C_Spot)
                    {
                        float fCos = dot(-stToLight, u_LightDirection[i].xyz);

                        if (fCos <= u_LightShape[i].w)
                            fPart = 0.0;
                        else if (fCos <= u_LightTheta[i])
                            fPart *= pow((fCos - u_LightShape[i].w) / (u_LightTheta[i] - u_LightShape[i].w), u_LightPosition[i].w);
                    }
                }
                stAmbient += u_LightAmbient[i].rgb * fPart;
                stDiffuse += u_LightDiffuse[i].rgb * (clamp(dot(stNormal, stToLight), 0.0, 1.0) * fPart);
            }
            stColor = vec4(stMaterialAmbient.rgb * stAmbient + stMaterialDiffuse.rgb * stDiffuse + stMaterialEmissive.rgb, stMaterialDiffuse.a);
        }
    }
    v_Color = clamp(stColor, 0.0, 1.0);
    for (i = 0; i < 4; i++)
        v_TexCoord[i] = fn_GetCoord(i, stNormal);
}

// What Direct3D 8 does with a vertex without a program: transformation, lights, fog, texture coordinates

layout(location = 0) in vec4 a_Position;
layout(location = 1) in vec3 a_Normal;
layout(location = 2) in vec4 a_Color;
layout(location = 3) in vec2 a_TexCoord0;
layout(location = 4) in vec2 a_TexCoord1;
layout(location = 5) in vec2 a_TexCoord2;
layout(location = 6) in vec2 a_TexCoord3;
layout(location = 7) in vec2 a_TexCoord4;

M_BLOCK(1, GLI_LightBlock)
M_IN_BLOCK ivec4 u_NbLights;
M_IN_BLOCK vec4 u_LightDiffuse[8];     // a: kind
M_IN_BLOCK vec4 u_LightAmbient[8];     // a: range
M_IN_BLOCK vec4 u_LightPosition[8];    // before the camera; w: falloff
M_IN_BLOCK vec4 u_LightDirection[8];   // before the camera; w: cos(theta / 2)
M_IN_BLOCK vec4 u_LightShape[8];       // constant, with the distance, with its square, cos(phi / 2)
M_END_BLOCK

M_PLACE(0) out vec4 v_Color;
M_PLACE(1) out float v_FogZ;
M_PLACE(2) out vec2 v_TexCoord[4];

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
    vec4 stColor = u_Vertex.y != 0 ? a_Color : vec4(1.0);
    vec3 stNormal = mat3(u_Normals) * a_Normal;
    int i;

    if (u_Vertex.z != 0 && dot(stNormal, stNormal) > 0.0)
        stNormal = normalize(stNormal);
    if (u_Vertex.x != 0)
    {
        // pixels have their middle at whole numbers there, here at halves
        vec2 st = (a_Position.xy + 0.5 - u_Viewport.xy) / u_Viewport.zw * 2.0 - 1.0;
        float w = a_Position.w != 0.0 ? 1.0 / a_Position.w : 1.0;

        gl_Position = vec4(st * w, a_Position.z * w, w);
        v_FogZ = -1.0;              // no fog
    }
    else
    {
        vec4 stEye = u_WorldView * vec4(a_Position.xyz, 1.0);
        vec4 stClip = u_Projection * stEye;

        // the first line is the top one
        gl_Position = vec4(stClip.x + stClip.w / u_Viewport.z, -stClip.y + stClip.w / u_Viewport.w, stClip.z, stClip.w);
        v_FogZ = abs(stEye.z);
        if (u_Vertex.w != 0)
        {
            vec4 stMaterialAmbient = u_ColorSource.x != 0 ? stColor : u_MaterialAmbient;
            vec4 stMaterialDiffuse = u_ColorSource.y != 0 ? stColor : u_MaterialDiffuse;
            vec4 stMaterialEmissive = u_ColorSource.z != 0 ? stColor : u_MaterialEmissive;
            vec3 stAmbient = u_Ambient.rgb, stDiffuse = vec3(0.0);

            for (i = 0; i < u_NbLights.x; i++)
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
                        else if (fCos <= u_LightDirection[i].w)
                            fPart *= pow((fCos - u_LightShape[i].w) / (u_LightDirection[i].w - u_LightShape[i].w), u_LightPosition[i].w);
                    }
                }
                stAmbient += u_LightAmbient[i].rgb * fPart;
                stDiffuse += u_LightDiffuse[i].rgb * (clamp(dot(stNormal, stToLight), 0.0, 1.0) * fPart);
            }
            stColor = vec4(stMaterialAmbient.rgb * stAmbient + stMaterialDiffuse.rgb * stDiffuse + stMaterialEmissive.rgb, stMaterialDiffuse.a);
        }
    }
#ifndef VULKAN
    gl_Position.z = gl_Position.z * 2.0 - gl_Position.w;        // depth goes from 0 to w there, from -w to w here
#endif
    v_Color = clamp(stColor, 0.0, 1.0);
    for (i = 0; i < 4; i++)
        v_TexCoord[i] = fn_GetCoord(i, stNormal);
}

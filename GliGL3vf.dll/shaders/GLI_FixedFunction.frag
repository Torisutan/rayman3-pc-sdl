// What Direct3D 8 does with a pixel without a program: texture stages, fog, alpha test

in vec4 v_Color;
in vec2 v_TexCoord[4];
in float v_FogZ;

uniform sampler2D u_Texture0;
uniform sampler2D u_Texture1;
uniform sampler2D u_Texture2;
uniform sampler2D u_Texture3;
uniform ivec4 u_StageColor[4];      // operation, two arguments, 1: there is a texture
uniform ivec4 u_StageAlpha[4];      // operation, two arguments
uniform int u_Fog;
uniform vec4 u_FogColor;
uniform vec4 u_FogRange;            // start, end
uniform ivec4 u_AlphaTest;          // on, comparison
uniform float u_AlphaRef;

out vec4 o_Color;

const int C_OpDisable = 1, C_OpSelectArg1 = 2, C_OpSelectArg2 = 3, C_OpModulate = 4, C_OpModulate2X = 5, C_OpAdd = 7, C_OpBlendCurrentAlpha = 16;
const int C_ArgDiffuse = 0, C_ArgCurrent = 1;
const int C_CompareEqual = 3, C_CompareLessEqual = 4, C_CompareGreaterEqual = 7;

vec4 fn_GetArg(int iArg, vec4 stCurrent, vec4 stTexture)
{
    return iArg == C_ArgDiffuse ? v_Color : iArg == C_ArgCurrent ? stCurrent : stTexture;
}

vec4 fn_Combine(int iOp, vec4 st1, vec4 st2, float fCurrentAlpha)
{
    if (iOp == C_OpSelectArg1)
        return st1;
    if (iOp == C_OpSelectArg2)
        return st2;
    if (iOp == C_OpModulate)
        return st1 * st2;
    if (iOp == C_OpModulate2X)
        return clamp(st1 * st2 * 2.0, 0.0, 1.0);
    if (iOp == C_OpAdd)
        return clamp(st1 + st2, 0.0, 1.0);
    return mix(st2, st1, fCurrentAlpha);        // C_OpBlendCurrentAlpha
}

// false: this stage and those behind it do nothing
bool fn_bStage(int i, vec4 stTexture, inout vec4 stCurrent)
{
    ivec4 stColor = u_StageColor[i], stAlpha = u_StageAlpha[i];
    vec4 st = stCurrent;

    if (stColor.x == C_OpDisable)
        return false;
    if (stColor.w == 0)
        stTexture = vec4(1.0);
    st.rgb = fn_Combine(stColor.x, fn_GetArg(stColor.y, stCurrent, stTexture), fn_GetArg(stColor.z, stCurrent, stTexture), stCurrent.a).rgb;
    if (stAlpha.x != C_OpDisable)
        st.a = fn_Combine(stAlpha.x, fn_GetArg(stAlpha.y, stCurrent, stTexture), fn_GetArg(stAlpha.z, stCurrent, stTexture), stCurrent.a).a;
    stCurrent = st;
    return true;
}

void main()
{
    vec4 st = v_Color;
    vec4 st0 = texture(u_Texture0, v_TexCoord[0]);
    vec4 st1 = texture(u_Texture1, v_TexCoord[1]);
    vec4 st2 = texture(u_Texture2, v_TexCoord[2]);
    vec4 st3 = texture(u_Texture3, v_TexCoord[3]);

    if (fn_bStage(0, st0, st) && fn_bStage(1, st1, st) && fn_bStage(2, st2, st))
        fn_bStage(3, st3, st);
    if (u_AlphaTest.x != 0)
    {
        float fAlpha = st.a * 255.0;

        if (u_AlphaTest.y == C_CompareGreaterEqual ? fAlpha < u_AlphaRef - 0.01 :
            u_AlphaTest.y == C_CompareLessEqual ? fAlpha > u_AlphaRef + 0.01 :
            u_AlphaTest.y == C_CompareEqual ? abs(fAlpha - u_AlphaRef) > 0.5 : false)
            discard;
    }
    if (u_Fog != 0 && v_FogZ >= 0.0)
        st.rgb = mix(u_FogColor.rgb, st.rgb, clamp((u_FogRange.y - v_FogZ) / (u_FogRange.y - u_FogRange.x), 0.0, 1.0));
    o_Color = st;
}

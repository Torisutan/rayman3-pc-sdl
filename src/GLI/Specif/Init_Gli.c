#include "GLI.h"
#include "ERM.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/Init_Gli.h"
#include "HMU.h"
#include "GAM.h"
#include "TMR.h"
#include "ENG.h"
#include "GLI/Specif/DispMode.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/Init_Gli.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DeviceCaps.h"
#include "GLI/Specif/PC_Surface.h"
#include "GLI/Specif/PC_TextureFormat.h"
#include "GLI/Specif/PC_DrawBuf.h"
#include "GAM/specif/PC/Initeng.h"
#include "RM3/Specif/PC_gameitf.h"
#include "Erm/Specif/ErmBreak.h"


long                     g_lGliInit;
long                     GLI_g_lFirstInit = 1;
unsigned long            GLI_g_ulFrameLength;

struct GLI_tdstMaterial_ *gs_hDefaultMaterial;
float GLI_g_a_xLightMap[512];
struct GLI_tdstInternalGlobalValuesFor3dEngine_* GLI_BIG_GLOBALS;

long GLI_xIsGliInit(void)
{
    return g_lGliInit == 1;
}

void GLI_vActivateEffects(unsigned long ulMask, BOOL bSet)
{
    if (bSet)
        GLI_BIG_GLOBALS->lActiveEffects |= ulMask;
    else
        GLI_BIG_GLOBALS->lActiveEffects &= ~ulMask;
}

void GLI_vAllowEffects(unsigned long ulMask, BOOL bSet)
{
    if (bSet)
        GLI_BIG_GLOBALS->lAllowedEffects |= ulMask;
    else
        GLI_BIG_GLOBALS->lAllowedEffects &= ~ulMask;
}

void GLI_xInitGli(void)
{
    if (g_lGliInit == 0)
    {
        g_lGliInit = 2;
        if (GLI_g_lFirstInit)
        {
            GLI_BIG_GLOBALS = (struct GLI_tdstInternalGlobalValuesFor3dEngine_ *)HMU_fn_p_vMalloc(sizeof(struct GLI_tdstInternalGlobalValuesFor3dEngine_), 1);
            GLI_BIG_GLOBALS->GLD_RenderingCounter = -1;
            GLI_BIG_GLOBALS->p_stActiveFog = NULL;
            GLI_BIG_GLOBALS->p_stLastComputedFog = NULL;
            GLI_BIG_GLOBALS->xFogIsOn = 0;
            GLI_BIG_GLOBALS->lAMirrorIsDetected = 0;
            GLI_BIG_GLOBALS->bDrawMirrorSymetric = 0;
            GLI_BIG_GLOBALS->lDisplayMenuIsDetected = 0;
            GLI_BIG_GLOBALS->xGlobalAlpha = 0.0f;
            GLI_BIG_GLOBALS->p_stCurrentCamera = NULL;
            GLI_BIG_GLOBALS->p_stSortedDrawList = NULL;
            GLI_BIG_GLOBALS->p_stReflectionMaskDrawList = NULL;
            GLI_BIG_GLOBALS->p_stReflectionDrawList = NULL;
            GLI_BIG_GLOBALS->p_stLightMapTexture = NULL;
            GLI_g_p_stLightMapTexture = NULL;
            GLI_xCreateMaterial(&gs_hDefaultMaterial);
            GLI_Material_fn_lSetTextureOp(gs_hDefaultMaterial, 0, GLI_C_ucOperatorOpaque);
            GLI_vResetTextures();
            GLI_vInitWaterplaneModule();
            GLI_xInitMatrixStack();
            GLI_vActivateEffects(GLI_C_lAllEffects, TRUE);
            GLI_vAllowEffects(GLI_C_lAllEffects, TRUE);
        }
        GLI_vCreateDevice(GAM_fn_hGetMainWindow(), GLI_fn_lIsFullScreenMode(), GLI_fn_lDisplayModeWidth(), GLI_fn_lDisplayModeHeight(), GLI_fn_lDisplayModeBPP());
        GLI_g_lFirstInit = 0;
        if (GLI_g_stCaps.fRefreshRate < 40.0f || GLI_g_stCaps.fRefreshRate >= 210.0f)
        {
            GLI_g_stCaps.fRefreshRate = 60.0f;
            GLI_g_stCaps.ulDriverCaps |= 0x40;
        }
        GLI_g_ulFrameLength = (unsigned long)(MTH_tdllInteger)(fn_ulTimerTickPerSecond(1) / GLI_g_stCaps.fRefreshRate);
        fn_vInitFrameLenght();
        g_lGliInit = 1;
        GLI_vCreateBlitTexture();
    }
}

void GLI_vCloseGli(void)
{
    if (g_lGliInit == 1)
    {
        GLI_vReleaseBlitTexture();
        g_lGliInit = 3;
        GLI_vCloseDevice();
        g_lGliInit = 0;
    }
}

void GLI_vInitLightMap(struct GLI_tdstTexture_ *p_stTexture)
{
    unsigned char *p_ucBuffer = NULL;
    long lNbValues = 512;
    long i;

    if (p_stTexture != NULL)
    {
        if (p_stTexture->uwRealHeight && p_stTexture->uwRealWidth)
        {
            lNbValues = p_stTexture->uwRealHeight;
            p_ucBuffer = (unsigned char *)HMU_fn_p_vMalloc(p_stTexture->uwRealHeight * p_stTexture->uwRealWidth * 4, 1);
            GLI_lReadTextureFile(p_stTexture, p_stTexture->szFileName, p_ucBuffer);
            if (p_stTexture->uwRealHeight > 512 || p_stTexture->uwRealWidth > 512)
            {
                Erm_M_vBreak();
            }
        }
        else
            Erm_fn_v_PrintErrMsg("Missing light map texture ...", "");
        for (i = 0; i < lNbValues; i++)
        {
            float xValue;

            if (p_ucBuffer != NULL)
                xValue = p_ucBuffer[i * p_stTexture->uwRealWidth * 4] * (1.0f / 255.0f);
            else
                xValue = i * (1.0f / 512.0f);
            GLI_g_a_xLightMap[i] = xValue * 2.0f;
        }
        if (p_ucBuffer != NULL)
            HMU_fn_vFree((void **)&p_ucBuffer, 1);
        FUN_00485940(p_stTexture, 1);
    }
}

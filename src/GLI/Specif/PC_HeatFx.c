#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "GLI.h"
#include "GEO.h"
#include "GAM.h"
#include "HMU.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/textu_st.h"

#include "ago.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_HeatFx.h"

BOOL                      GLI_g_bHeatFxSupportIsKnown;
BOOL                      GLI_g_bHeatFxIsSupported;
BOOL                      GLI_g_bHeatFxIsCreated;
IDirect3DTexture8        *GLI_g_p_stHeatTexture;
PALETTEENTRY             *GLI_g_d_stHeatPalette;
unsigned long             GLI_g_ulHeatTime;
unsigned long             GLI_g_ulHeatPeriod;
signed char              *GLI_g_d_cHeatSteps;
unsigned long             GLI_g_ulNbHeatSteps;
unsigned long             GLI_g_ulHeatFxNotUsed;
unsigned long             GLI_g_ulHeatFxStage;
struct GLI_tdstMaterial_ *GLI_g_hHeatMaterial;
signed char              *GLI_g_d_cHeatTexels;
unsigned long             GLI_g_ulHeatTextureSize = 32;

void GLI_vFillHeatTexture(void);

void GLI_vSetHeatFxSize(unsigned long ulSize)
{
    GLI_g_ulHeatTextureSize = ulSize / 4;
}

BOOL GLI_bIsHeatFxSupported(D3DCAPS8 *p_stCaps)
{
    if (!GLI_g_bHeatFxSupportIsKnown && p_stCaps != NULL)
    {
        GLI_g_bHeatFxIsSupported = p_stCaps->TextureOpCaps & D3DTEXOPCAPS_DISABLE;
        GLI_g_bHeatFxSupportIsKnown = TRUE;
    }
    return GLI_g_bHeatFxIsSupported;
}

BOOL GLI_bCreateHeatFx(struct GLI_tdstMaterial_ *hMaterial)
{
    long i;
    long lColor;

    if (!GLI_g_bHeatFxIsCreated)
    {
        GLI_g_hHeatMaterial = hMaterial;
        GLI_g_ulHeatPeriod = (long)(g_stEngineStructure.stEngineTimer.xFrameLength * 1000.0f) * 3;
        if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->CreateTexture(GLI_g_p_stD3DDevice, GLI_g_ulHeatTextureSize, GLI_g_ulHeatTextureSize, 1, 0, D3DFMT_P8, D3DPOOL_MANAGED, &GLI_g_p_stHeatTexture)))
            return FALSE;
        GLI_g_d_cHeatSteps = (signed char *)HMU_fn_p_vMalloc(GLI_g_ulHeatTextureSize * GLI_g_ulHeatTextureSize, 1);
        GLI_vFillHeatTexture();
        GLI_g_d_stHeatPalette = (PALETTEENTRY *)HMU_fn_p_vMalloc(256 * sizeof(PALETTEENTRY), 1);
        for (i = 0; i < 127; i++)
        {
            lColor = i * 2;
            GLI_g_d_stHeatPalette[i].peRed = (BYTE)lColor;
            GLI_g_d_stHeatPalette[i].peGreen = (BYTE)lColor;
            GLI_g_d_stHeatPalette[i].peBlue = (BYTE)lColor;
            GLI_g_d_stHeatPalette[i].peFlags = (BYTE)lColor;
        }
        for (i = 127; i < 256; i++)
        {
            lColor = (255 - i) * 2;
            GLI_g_d_stHeatPalette[i].peRed = (BYTE)lColor;
            GLI_g_d_stHeatPalette[i].peGreen = (BYTE)lColor;
            GLI_g_d_stHeatPalette[i].peBlue = (BYTE)lColor;
            GLI_g_d_stHeatPalette[i].peFlags = (BYTE)lColor;
        }
        if (FAILED(GLI_g_p_stD3DDevice->lpVtbl->SetPaletteEntries(GLI_g_p_stD3DDevice, GLI_C_ulHeatPalette, GLI_g_d_stHeatPalette)))
        {
            GLI_vReleaseHeatFx();
            return FALSE;
        }
        GLI_g_ulHeatFxStage = 0;
        GLI_g_bHeatFxIsCreated = TRUE;
    }
    return TRUE;
}

void GLI_vFillHeatTexture(void)
{
    struct _D3DLOCKED_RECT stRect;
    unsigned long  i;
    HRESULT        hr;

    hr = GLI_g_p_stHeatTexture->lpVtbl->LockRect(GLI_g_p_stHeatTexture, 0, &stRect, NULL, 0);
    if (SUCCEEDED(hr))
    {
        GLI_g_d_cHeatTexels = (signed char *)stRect.pBits;
        for (i = 0; i < GLI_g_ulHeatTextureSize * GLI_g_ulHeatTextureSize; i++)
            GLI_g_d_cHeatTexels[i] = (signed char)FLOAT_RANGED_RANDOM(-10.0f, 10.0f);
        hr = GLI_g_p_stHeatTexture->lpVtbl->UnlockRect(GLI_g_p_stHeatTexture, 0);
    }
    if (FAILED(hr))
    {
        GLI_vReleaseHeatFx();
        return;
    }
    GLI_g_d_cHeatTexels = NULL;
    for (i = 0; i < GLI_g_ulHeatTextureSize * GLI_g_ulHeatTextureSize; i++)
        GLI_g_d_cHeatSteps[i] = (FLOAT_RANGED_RANDOM(-1.0f, 1.0f) > 0.0f) ? 1 : -1;
}

void GLI_vReleaseHeatFx(void)
{
    if (GLI_g_d_cHeatSteps != NULL)
    {
        HMU_fn_vFree((void **)&GLI_g_d_cHeatSteps, 1);
        GLI_g_d_cHeatSteps = NULL;
    }
    if (GLI_g_d_stHeatPalette != NULL)
    {
        HMU_fn_vFree((void **)&GLI_g_d_stHeatPalette, 1);
        GLI_g_d_stHeatPalette = NULL;
    }
    if (GLI_g_p_stHeatTexture != NULL)
    {
        GLI_g_p_stHeatTexture->lpVtbl->Release(GLI_g_p_stHeatTexture);
        GLI_g_p_stHeatTexture = NULL;
    }
    GLI_g_bHeatFxIsCreated = FALSE;
    GLI_g_ulHeatFxNotUsed = 0;
    GLI_g_ulHeatTime = 0;
}

BOOL GLI_bLockHeatTexture(void)
{
    struct _D3DLOCKED_RECT stRect;

    if (GLI_g_d_cHeatTexels == NULL && GLI_g_p_stHeatTexture != NULL)
    {
        GLI_g_p_stHeatTexture->lpVtbl->LockRect(GLI_g_p_stHeatTexture, 0, &stRect, NULL, 0);
        GLI_g_d_cHeatTexels = (signed char *)stRect.pBits;
        return TRUE;
    }
    return FALSE;
}

void GLI_vUnlockHeatTexture(void)
{
    GLI_g_p_stHeatTexture->lpVtbl->UnlockRect(GLI_g_p_stHeatTexture, 0);
    GLI_g_d_cHeatTexels = NULL;
}

void GLI_vAnimateHeatTexture(void)
{
    signed char   *p_cTexel;
    signed char   *p_cStep;
    signed char    cStep;
    signed char    cTexel;
    unsigned long  i;
    unsigned long  ulTime;

    if (GLI_bLockHeatTexture())
    {
        ulTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
        if (!GLI_g_ulHeatTime || GLI_g_ulHeatTime > ulTime)
            GLI_g_ulHeatTime = ulTime;
        while (GLI_g_ulHeatTime < g_stEngineStructure.stEngineTimer.ulCurrentTimerCount)
        {
            GLI_g_ulNbHeatSteps++;
            p_cStep = GLI_g_d_cHeatSteps;
            p_cTexel = GLI_g_d_cHeatTexels;
            for (i = GLI_g_ulHeatTextureSize * GLI_g_ulHeatTextureSize; i != 0; i--)
            {
                cTexel = *p_cTexel;
                cStep = *p_cStep;
                if (cTexel == cStep * 10)
                {
                    cStep = -cStep;
                    *p_cStep = cStep;
                }
                *p_cTexel = cStep + cTexel;
                p_cTexel++;
                p_cStep++;
            }
            GLI_g_ulHeatTime += GLI_g_ulHeatPeriod;
        }
        GLI_vUnlockHeatTexture();
    }
}

long GLI_lIsHeatFxElement(struct GEO_tdstElementIndexedTriangles_* p_stElement)
{
    struct GLI_tdstMaterial_* p_stMaterial = p_stElement->hVisualMaterial;
    long bFound = FALSE;
    unsigned long i;
    char *p_szName;

    for (i = 0; i < 4; i++)
    {
        if (p_stMaterial->a_stMultiMaterial[i].pst_Texture != NULL)
        {
            p_szName = p_stMaterial->a_stMultiMaterial[i].pst_Texture->szFileName;
            if (p_szName != NULL && *p_szName != 0 && (strstr(p_szName, "_heatfx") != NULL || strstr(p_szName, "_HEATFX") != NULL))
            {
                GLI_g_ulHeatFxStage = i;
                bFound = TRUE;
                break;
            }
        }
    }
    return bFound;
}

void GLI_vSetHeatTexture(void)
{
    GLI_g_p_stD3DDevice->lpVtbl->SetCurrentTexturePalette(GLI_g_p_stD3DDevice, GLI_C_ulHeatPalette);
    GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, GLI_g_p_stHeatTexture);
}

#include "GLI.h"
#include "GAM.h"
#include "MTH.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/PixFmt.h"
#include "FIL/Specif/PC_Pict.h"
#include "HMU.h"
#include "TMP.h"
#include "FIL/Specif/PC_ConcatFile.h"
#include "FIL/Specif/PC_File.h"
#include "GLI/Specif/PC_Surface.h"
#include "ago/AGO.h"


unsigned char GAM_fn_bLoadBitmapForAGO(int lNum, char *p_szPicture, unsigned char ucType, int lViewport, struct MTH3D_tdstVector_ *p_stPosition, struct MTH3D_tdstVector_ *p_stSize)
{
    char *p_szPath;
    char *p_szFileName;
    char szFileName[260];
    struct FIL_tdstGF_ stGF;
    struct GLD_stPixelFormat stSurfaceFormat;
    struct GLD_stPixelFormat stFormat;
    IDirect3DSurface8 *p_stSurface;
    unsigned char *p_ucBitMap = NULL;
    unsigned char *p_ucBuffer;
    unsigned char ucBitsPerPixel;
    unsigned char ucSurfaceBitsPerPixel;
    unsigned long ulWidth;
    unsigned long i;

    if (ucType == 2)
    {
        AGO_fn_vSetBitmap(0, lNum, &p_stPosition->xX, &p_stSize->xX, NULL, 0, 0);
        return 1;
    }
    if (ucType == 1)
    {
        p_szPath = p_szPicture;
        p_szFileName = NULL;
    }
    else
    {
        strcpy(szFileName, p_szPicture);
        p_szPath = NULL;
        p_szFileName = szFileName;
    }

    FIL_fn_vLoadJPG(p_szPath, p_szFileName, &stGF);
    if (stGF.p_ucBitMap == NULL)
        FIL_fn_vLoadPNG(p_szPath, p_szFileName, &stGF);
    if (stGF.p_ucBitMap == NULL)
        FIL_fn_vLoadBMPWithoutInvertPicture(p_szPath, p_szFileName, &stGF);
    if (stGF.p_ucBitMap == NULL)
        FIL_fn_vLoadTGAWithoutInvertPicture(p_szPath, p_szFileName, &stGF);
    if (stGF.p_ucBitMap == NULL)
        FIL_fn_vLoadGFWithoutInvertPicture(p_szPath, p_szFileName, &stGF);
    if (stGF.p_ucBitMap == NULL)
        return 0;

    ucBitsPerPixel = stGF.ucBytesPerPixel * 8;
    ulWidth = stGF.ulWidth + (stGF.ulWidth & 1);
    if (ulWidth != stGF.ulWidth)
    {
        p_ucBitMap = TMP_M_p_Malloc(stGF.ucBytesPerPixel * stGF.ulHeight * ulWidth);
        for (i = 0; i < stGF.ulHeight; i++)
        {
            memcpy(p_ucBitMap + stGF.ucBytesPerPixel * i * ulWidth, stGF.p_ucBitMap + stGF.ucBytesPerPixel * i * stGF.ulWidth, ucBitsPerPixel * stGF.ulWidth / 8);
            memset(p_ucBitMap + (i * ulWidth + stGF.ulWidth) * stGF.ucBytesPerPixel, 0, (ulWidth - stGF.ulWidth) * stGF.ucBytesPerPixel);
        }
    }
    else
        p_ucBitMap = stGF.p_ucBitMap;

    ucSurfaceBitsPerPixel = GLI_fn_ucCreateSurfaceForBlit(&p_stSurface, ulWidth, stGF.ulHeight, ucBitsPerPixel);
    p_ucBuffer = GLI_fn_p_ucLockSurfaceForBlit(p_stSurface);
    if (ucSurfaceBitsPerPixel == ucBitsPerPixel)
        memcpy(p_ucBuffer, p_ucBitMap, ucSurfaceBitsPerPixel * stGF.ulHeight * ulWidth / 8);
    else if (ucSurfaceBitsPerPixel == 32 && ucBitsPerPixel == 24)
        GLI_vCopy24To32BitsPerPixel(p_ucBuffer, p_ucBitMap, ulWidth, stGF.ulHeight);
    else if (ucSurfaceBitsPerPixel == 16 && ucBitsPerPixel == 24)
    {
        GLD_vBitmapConvert24bTo16bPixelFormat((unsigned short *)p_ucBuffer, p_ucBitMap, ulWidth, stGF.ulHeight);
        GLD_vSetDefinedPixelFormat(&stFormat, 12);
        GLI_fn_vGetPixelFormatOfSurfaceForBlit(p_stSurface, &stSurfaceFormat);
        GLD_vBitmapConvert16bPixelFormat(&stSurfaceFormat, &stFormat, (unsigned short *)p_ucBuffer, stGF.ulHeight * ulWidth * 2);
    }
    else
    {
        if (p_ucBitMap != stGF.p_ucBitMap && p_ucBitMap != NULL)
            TMP_M_Free(p_ucBitMap);
        FIL_fn_vFreePicture(&stGF);
        GLI_fn_vFreeSurfaceForBlit(&p_stSurface);
        return 0;
    }

    GLI_fn_vUnlockSurfaceForBlit(p_stSurface, &p_ucBuffer);
    AGO_fn_vSetBitmap(lViewport, lNum, &p_stPosition->xX, &p_stSize->xX, p_stSurface, ulWidth, stGF.ulHeight);
    FIL_fn_vFreePicture(&stGF);
    return 1;
}

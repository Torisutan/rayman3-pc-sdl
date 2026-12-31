/* GliGL3vf.h : the OpenGL 3.3 (core profile) driver, linked into the program. Its table is GLI_g_stDriverGL3 (GLI/Specif/GLI_Drivers.h).

   Everything is drawn into a picture of its own (gl_dev.c) whose first line is the top one, as Direct3D has it; textures and
   pictures rendered into are the same way up then. Only on its way into the window the picture is turned over. */
#ifndef __GLIGL3VF_H__
#define __GLIGL3VF_H__

#include <SDL3/SDL.h>
#include <SDL3/SDL_opengl.h>
#include "GLI/Specif/GLI_Drivers.h"

/* the functions of OpenGL the driver calls, looked up when the context is there */
#define GLI_GL3_M_FUNCTIONS \
    M(void, ActiveTexture, (GLenum eUnit)) \
    M(void, AttachShader, (GLuint uiProgram, GLuint uiShader)) \
    M(void, BindAttribLocation, (GLuint uiProgram, GLuint uiIndex, const GLchar *szName)) \
    M(void, BindBuffer, (GLenum eTarget, GLuint uiBuffer)) \
    M(void, BindFramebuffer, (GLenum eTarget, GLuint uiFrame)) \
    M(void, BindRenderbuffer, (GLenum eTarget, GLuint uiBuffer)) \
    M(void, BindSampler, (GLuint uiUnit, GLuint uiSampler)) \
    M(void, BindTexture, (GLenum eTarget, GLuint uiTexture)) \
    M(void, BindVertexArray, (GLuint uiArray)) \
    M(void, BlendEquation, (GLenum eMode)) \
    M(void, BlendFunc, (GLenum eSource, GLenum eDest)) \
    M(void, BlitFramebuffer, (GLint x0, GLint y0, GLint x1, GLint y1, GLint dx0, GLint dy0, GLint dx1, GLint dy1, GLbitfield ulMask, GLenum eFilter)) \
    M(void, BufferData, (GLenum eTarget, GLsizeiptr lSize, const void *p_vData, GLenum eUsage)) \
    M(void, BufferSubData, (GLenum eTarget, GLintptr lOffset, GLsizeiptr lSize, const void *p_vData)) \
    M(GLenum, CheckFramebufferStatus, (GLenum eTarget)) \
    M(void, Clear, (GLbitfield ulMask)) \
    M(void, ClearColor, (GLfloat fRed, GLfloat fGreen, GLfloat fBlue, GLfloat fAlpha)) \
    M(void, ClearDepth, (GLdouble dDepth)) \
    M(void, ClearStencil, (GLint iValue)) \
    M(void, ColorMask, (GLboolean bRed, GLboolean bGreen, GLboolean bBlue, GLboolean bAlpha)) \
    M(void, CompileShader, (GLuint uiShader)) \
    M(GLuint, CreateProgram, (void)) \
    M(GLuint, CreateShader, (GLenum eType)) \
    M(void, CullFace, (GLenum eMode)) \
    M(void, DeleteBuffers, (GLsizei lNb, const GLuint *d_uiBuffers)) \
    M(void, DeleteFramebuffers, (GLsizei lNb, const GLuint *d_uiFrames)) \
    M(void, DeleteRenderbuffers, (GLsizei lNb, const GLuint *d_uiBuffers)) \
    M(void, DeleteShader, (GLuint uiShader)) \
    M(void, DeleteTextures, (GLsizei lNb, const GLuint *d_uiTextures)) \
    M(void, DepthFunc, (GLenum eFunc)) \
    M(void, DepthMask, (GLboolean bWrite)) \
    M(void, Disable, (GLenum eWhat)) \
    M(void, DisableVertexAttribArray, (GLuint uiIndex)) \
    M(void, DrawArrays, (GLenum eMode, GLint iFirst, GLsizei lNb)) \
    M(void, DrawElementsBaseVertex, (GLenum eMode, GLsizei lNb, GLenum eType, const void *p_vFirst, GLint iFirstVertex)) \
    M(void, Enable, (GLenum eWhat)) \
    M(void, EnableVertexAttribArray, (GLuint uiIndex)) \
    M(void, FramebufferRenderbuffer, (GLenum eTarget, GLenum eWhere, GLenum eKind, GLuint uiBuffer)) \
    M(void, FramebufferTexture2D, (GLenum eTarget, GLenum eWhere, GLenum eKind, GLuint uiTexture, GLint iLevel)) \
    M(void, FrontFace, (GLenum eMode)) \
    M(void, GenBuffers, (GLsizei lNb, GLuint *d_uiBuffers)) \
    M(void, GenFramebuffers, (GLsizei lNb, GLuint *d_uiFrames)) \
    M(void, GenRenderbuffers, (GLsizei lNb, GLuint *d_uiBuffers)) \
    M(void, GenSamplers, (GLsizei lNb, GLuint *d_uiSamplers)) \
    M(void, GenTextures, (GLsizei lNb, GLuint *d_uiTextures)) \
    M(void, GenVertexArrays, (GLsizei lNb, GLuint *d_uiArrays)) \
    M(void, GenerateMipmap, (GLenum eTarget)) \
    M(GLenum, GetError, (void)) \
    M(void, GetProgramInfoLog, (GLuint uiProgram, GLsizei lSize, GLsizei *p_lLength, GLchar *szLog)) \
    M(void, GetProgramiv, (GLuint uiProgram, GLenum eWhat, GLint *p_iValue)) \
    M(void, GetShaderInfoLog, (GLuint uiShader, GLsizei lSize, GLsizei *p_lLength, GLchar *szLog)) \
    M(void, GetShaderiv, (GLuint uiShader, GLenum eWhat, GLint *p_iValue)) \
    M(const GLubyte *, GetString, (GLenum eWhat)) \
    M(GLint, GetUniformLocation, (GLuint uiProgram, const GLchar *szName)) \
    M(void, LinkProgram, (GLuint uiProgram)) \
    M(void *, MapBufferRange, (GLenum eTarget, GLintptr lOffset, GLsizeiptr lSize, GLbitfield ulAccess)) \
    M(void, PixelStorei, (GLenum eWhat, GLint iValue)) \
    M(void, ReadPixels, (GLint x, GLint y, GLsizei lWidth, GLsizei lHeight, GLenum eFormat, GLenum eType, void *p_vPixels)) \
    M(void, RenderbufferStorage, (GLenum eTarget, GLenum eFormat, GLsizei lWidth, GLsizei lHeight)) \
    M(void, SamplerParameteri, (GLuint uiSampler, GLenum eWhat, GLint iValue)) \
    M(void, Scissor, (GLint x, GLint y, GLsizei lWidth, GLsizei lHeight)) \
    M(void, ShaderSource, (GLuint uiShader, GLsizei lNb, const GLchar *const *d_szSource, const GLint *d_iLengths)) \
    M(void, StencilFunc, (GLenum eFunc, GLint iRef, GLuint uiMask)) \
    M(void, StencilMask, (GLuint uiMask)) \
    M(void, StencilOp, (GLenum eFail, GLenum eZFail, GLenum ePass)) \
    M(void, TexImage2D, (GLenum eTarget, GLint iLevel, GLint iFormat, GLsizei lWidth, GLsizei lHeight, GLint iBorder, GLenum eFormat, GLenum eType, const void *p_vPixels)) \
    M(void, TexParameteri, (GLenum eTarget, GLenum eWhat, GLint iValue)) \
    M(void, TexSubImage2D, (GLenum eTarget, GLint iLevel, GLint x, GLint y, GLsizei lWidth, GLsizei lHeight, GLenum eFormat, GLenum eType, const void *p_vPixels)) \
    M(void, Uniform1f, (GLint iWhere, GLfloat fValue)) \
    M(void, Uniform1i, (GLint iWhere, GLint iValue)) \
    M(void, Uniform3fv, (GLint iWhere, GLsizei lNb, const GLfloat *d_fValues)) \
    M(void, Uniform4fv, (GLint iWhere, GLsizei lNb, const GLfloat *d_fValues)) \
    M(void, Uniform4iv, (GLint iWhere, GLsizei lNb, const GLint *d_iValues)) \
    M(void, UniformMatrix3fv, (GLint iWhere, GLsizei lNb, GLboolean bTranspose, const GLfloat *d_fValues)) \
    M(void, UniformMatrix4fv, (GLint iWhere, GLsizei lNb, GLboolean bTranspose, const GLfloat *d_fValues)) \
    M(GLboolean, UnmapBuffer, (GLenum eTarget)) \
    M(void, UseProgram, (GLuint uiProgram)) \
    M(void, VertexAttribPointer, (GLuint uiIndex, GLint iSize, GLenum eType, GLboolean bNormalized, GLsizei lStride, const void *p_vOffset)) \
    M(void, Viewport, (GLint x, GLint y, GLsizei lWidth, GLsizei lHeight))

#define M(tdxResult, Name, Args) tdxResult (APIENTRY *p_fn_##Name) Args;
struct GLI_GL3_tdstFunctions_
{
    GLI_GL3_M_FUNCTIONS
};
#undef M

extern struct GLI_GL3_tdstFunctions_ GLI_GL3_g_stFunctions;
#define M_GL(Name) GLI_GL3_g_stFunctions.p_fn_##Name

/* a texture, or a picture something is drawn into */
struct GLI_tdstDriverTexture_
{
    GLuint uiTexture;
    GLuint uiFrame;                             /* only when something is rendered into it */
    GLuint uiDepth;
    unsigned long ulWidth, ulHeight;
    enum GLI_tdeTextureFormat_ eFormat;
    unsigned char *p_ucLocked;                  /* what the game writes and reads; there from the first lock on */
    unsigned long ulPalette;                    /* state of the palette its colours were made with */
};

/* gl_dev.c */
extern struct GLI_tdstDriverTexture_ GLI_GL3_g_stScreen;       /* the picture being drawn */
extern unsigned long GLI_GL3_g_ulTargetWidth, GLI_GL3_g_ulTargetHeight;        /* what is drawn into now */
extern ACP_tdxBool GLI_GL3_g_bScreenHasAlpha;
ACP_tdxBool GLI_GL3_fn_bCreateDevice(struct GLI_tdstDriverDevice_ *p_stDevice);
void GLI_GL3_fn_vReleaseDevice(void);
void GLI_GL3_fn_vGetCaps(struct GLI_tdstDriverCaps_ *p_stCaps);
void GLI_GL3_fn_vShowPicture(void);
void GLI_GL3_fn_vSetTarget(const struct GLI_tdstDriverTexture_ *p_stTexture);
ACP_tdxBool GLI_GL3_fn_bCreateFrame(struct GLI_tdstDriverTexture_ *p_stTexture, ACP_tdxBool bWithDepth);

/* gl_draw.c */
ACP_tdxBool GLI_GL3_fn_bInitDraw(void);
void GLI_GL3_fn_vClear(unsigned long ulClear, unsigned long ulColor, MTH_tdxReal xZ, unsigned long ulStencil);
void GLI_GL3_fn_vMakeBlack(void);
void GLI_GL3_fn_vSetRenderState(enum GLI_tdeRenderState_ eState, unsigned long ulValue);
void GLI_GL3_fn_vSetStageState(unsigned long ulStage, enum GLI_tdeStageState_ eState, unsigned long ulValue);
void GLI_GL3_fn_vSetTransform(unsigned long eTransform, const struct GLI_tdstMatrix_ *p_stMatrix);
void GLI_GL3_fn_vSetMaterial(const struct GLI_tdstDriverMaterial_ *p_stMaterial);
void GLI_GL3_fn_vSetLight(unsigned long ulLight, const struct GLI_tdstDriverLight_ *p_stLight);
void GLI_GL3_fn_vEnableLight(unsigned long ulLight, ACP_tdxBool bOn);
void GLI_GL3_fn_vSetViewport(unsigned long ulLeft, unsigned long ulTop, unsigned long ulWidth, unsigned long ulHeight);
void GLI_GL3_fn_vSetTexture(unsigned long ulStage, struct GLI_tdstDriverTexture_ *p_stTexture);
void GLI_GL3_fn_vForgetTexture(const struct GLI_tdstDriverTexture_ *p_stTexture);
void GLI_GL3_fn_vSetVertexFormat(unsigned long ulFormat);
void GLI_GL3_fn_vSetVertexStream(unsigned long ulStream, struct GLI_tdstDriverBuffer_ *p_stBuffer, unsigned long ulVertexSize);
void GLI_GL3_fn_vSetIndices(struct GLI_tdstDriverBuffer_ *p_stBuffer, unsigned long ulFirstVertex);
void GLI_GL3_fn_vDrawPrimitives(enum GLI_tdePrimitive_ ePrimitive, unsigned long ulFirstVertex, unsigned long ulNbPrimitives);
void GLI_GL3_fn_vDrawIndexedPrimitives(enum GLI_tdePrimitive_ ePrimitive, unsigned long ulNbVertices, unsigned long ulFirstIndex, unsigned long ulNbPrimitives);

/* gl_buf.c */
GLuint GLI_GL3_fn_uiGetBuffer(const struct GLI_tdstDriverBuffer_ *p_stBuffer);
struct GLI_tdstDriverBuffer_ *GLI_GL3_fn_p_stCreateVertexBuffer(unsigned long ulSize, unsigned long ulFormat, ACP_tdxBool bCanBeRead);
struct GLI_tdstDriverBuffer_ *GLI_GL3_fn_p_stCreateIndexBuffer(unsigned long ulSize, ACP_tdxBool bCanBeRead);
void GLI_GL3_fn_vReleaseBuffer(struct GLI_tdstDriverBuffer_ *p_stBuffer);
void GLI_GL3_fn_vForgetBuffer(const struct GLI_tdstDriverBuffer_ *p_stBuffer);         /* gl_draw.c */
unsigned long GLI_GL3_fn_ulGetBufferSize(struct GLI_tdstDriverBuffer_ *p_stBuffer);
void *GLI_GL3_fn_p_vLockBuffer(struct GLI_tdstDriverBuffer_ *p_stBuffer, unsigned long ulOffset, unsigned long ulSize, enum GLI_tdeLock_ eLock);
ACP_tdxBool GLI_GL3_fn_bUnlockBuffer(struct GLI_tdstDriverBuffer_ *p_stBuffer);

/* gl_tex.c */
enum GLI_tdeTextureFormat_ GLI_GL3_fn_eGetScreenFormat(void);
ACP_tdxBool GLI_GL3_fn_bIsTextureFormatSupported(enum GLI_tdeTextureFormat_ eFormat);
struct GLI_tdstDriverTexture_ *GLI_GL3_fn_p_stCreateTexture(unsigned long ulWidth, unsigned long ulHeight, unsigned long ulNbLevels, enum GLI_tdeTextureFormat_ eFormat);
struct GLI_tdstDriverTexture_ *GLI_GL3_fn_p_stCreateRenderTexture(unsigned long ulWidth, unsigned long ulHeight);
struct GLI_tdstDriverTexture_ *GLI_GL3_fn_p_stLoadTextureFromFile(const char *p_szFileName, unsigned long *p_ulWidth, unsigned long *p_ulHeight);
void GLI_GL3_fn_vReleaseTexture(struct GLI_tdstDriverTexture_ *p_stTexture);
void GLI_GL3_fn_vCopyInTexture(struct GLI_tdstDriverTexture_ *p_stTexture, unsigned long ulLevel, const void *p_vPixels, unsigned long ulPitch, enum GLI_tdeTextureFormat_ eFormat);
void *GLI_GL3_fn_p_vLockTexture(struct GLI_tdstDriverTexture_ *p_stTexture, long *p_lPitch);
void GLI_GL3_fn_vUnlockTexture(struct GLI_tdstDriverTexture_ *p_stTexture);
void GLI_GL3_fn_vSetPalette(unsigned long ulPalette, const struct GLI_tdstPaletteColor_ *a_stColors);
void GLI_GL3_fn_vSelectPalette(unsigned long ulPalette);
void GLI_GL3_fn_vColorTexture(struct GLI_tdstDriverTexture_ *p_stTexture);     /* before it is drawn: with the palette selected */
ACP_tdxBool GLI_GL3_fn_bBeginRenderInTexture(struct GLI_tdstDriverTexture_ *p_stTexture);
void GLI_GL3_fn_vEndRenderInTexture(void);
void GLI_GL3_fn_vDrawPicture(const struct GLI_tdstPicture_ *p_stPicture, long lLeft, long lTop, long lRight, long lBottom);
ACP_tdxBool GLI_GL3_fn_bReadDrawnPicture(struct GLI_tdstPicture_ *p_stPicture, long lLeft, long lTop, long lRight, long lBottom);
struct GLI_tdstPicture_ *GLI_GL3_fn_p_stGetShownPicture(void);

#endif

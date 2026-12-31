/* gl_buf.c : buffers of vertices and indices */
#include "GliGL3vf/GliGL3vf.h"

struct GLI_tdstDriverBuffer_
{
    GLuint uiBuffer;
    unsigned long ulSize;
    unsigned char *p_ucCopy;                    /* only when the game reads it again; the others are written directly */
    unsigned long ulLockedOffset, ulLockedSize; /* of p_ucCopy, size 0: nothing to send */
};

GLuint GLI_GL3_fn_uiGetBuffer(const struct GLI_tdstDriverBuffer_ *p_stBuffer)
{
    return p_stBuffer != NULL ? p_stBuffer->uiBuffer : 0;
}

/* always bound as something to copy: what is bound for drawing belongs to gl_draw.c */
static struct GLI_tdstDriverBuffer_ *fn_p_stCreateBuffer(unsigned long ulSize, ACP_tdxBool bCanBeRead)
{
    struct GLI_tdstDriverBuffer_ *p_stBuffer = (struct GLI_tdstDriverBuffer_ *)SDL_calloc(1, sizeof(struct GLI_tdstDriverBuffer_));

    if (p_stBuffer == NULL)
        return NULL;
    p_stBuffer->ulSize = ulSize;
    if (bCanBeRead && (p_stBuffer->p_ucCopy = (unsigned char *)SDL_calloc(1, ulSize)) == NULL)
    {
        SDL_free(p_stBuffer);
        return NULL;
    }
    M_GL(GenBuffers)(1, &p_stBuffer->uiBuffer);
    M_GL(BindBuffer)(GL_COPY_WRITE_BUFFER, p_stBuffer->uiBuffer);
    M_GL(BufferData)(GL_COPY_WRITE_BUFFER, ulSize, p_stBuffer->p_ucCopy, bCanBeRead ? GL_STATIC_DRAW : GL_STREAM_DRAW);
    return p_stBuffer;
}

struct GLI_tdstDriverBuffer_ *GLI_GL3_fn_p_stCreateVertexBuffer(unsigned long ulSize, unsigned long ulFormat, ACP_tdxBool bCanBeRead)
{
    return fn_p_stCreateBuffer(ulSize, bCanBeRead);
}

struct GLI_tdstDriverBuffer_ *GLI_GL3_fn_p_stCreateIndexBuffer(unsigned long ulSize, ACP_tdxBool bCanBeRead)
{
    return fn_p_stCreateBuffer(ulSize, bCanBeRead);
}

void GLI_GL3_fn_vReleaseBuffer(struct GLI_tdstDriverBuffer_ *p_stBuffer)
{
    GLI_SHR_fn_vForgetBuffer(p_stBuffer);
    M_GL(DeleteBuffers)(1, &p_stBuffer->uiBuffer);
    SDL_free(p_stBuffer->p_ucCopy);
    SDL_free(p_stBuffer);
}

unsigned long GLI_GL3_fn_ulGetBufferSize(struct GLI_tdstDriverBuffer_ *p_stBuffer)
{
    return p_stBuffer->ulSize;
}

void *GLI_GL3_fn_p_vLockBuffer(struct GLI_tdstDriverBuffer_ *p_stBuffer, unsigned long ulOffset, unsigned long ulSize, enum GLI_tdeLock_ eLock)
{
    GLbitfield ulAccess = GL_MAP_WRITE_BIT;

    if (ulOffset >= p_stBuffer->ulSize)
        return NULL;
    if (ulSize == 0 || ulSize > p_stBuffer->ulSize - ulOffset)
        ulSize = p_stBuffer->ulSize - ulOffset;
    if (p_stBuffer->p_ucCopy != NULL)
    {
        p_stBuffer->ulLockedOffset = ulOffset;
        p_stBuffer->ulLockedSize = eLock == GLI_E_LockReadOnly ? 0 : ulSize;
        return p_stBuffer->p_ucCopy + ulOffset;
    }
    if (eLock == GLI_E_LockNoOverwrite)
        ulAccess |= GL_MAP_UNSYNCHRONIZED_BIT;
    else if (eLock == GLI_E_LockDiscard)
        ulAccess |= GL_MAP_INVALIDATE_BUFFER_BIT;
    M_GL(BindBuffer)(GL_COPY_WRITE_BUFFER, p_stBuffer->uiBuffer);
    return M_GL(MapBufferRange)(GL_COPY_WRITE_BUFFER, ulOffset, ulSize, ulAccess);
}

ACP_tdxBool GLI_GL3_fn_bUnlockBuffer(struct GLI_tdstDriverBuffer_ *p_stBuffer)
{
    M_GL(BindBuffer)(GL_COPY_WRITE_BUFFER, p_stBuffer->uiBuffer);
    if (p_stBuffer->p_ucCopy == NULL)
        return M_GL(UnmapBuffer)(GL_COPY_WRITE_BUFFER) != GL_FALSE;
    if (p_stBuffer->ulLockedSize == p_stBuffer->ulSize)
        M_GL(BufferData)(GL_COPY_WRITE_BUFFER, p_stBuffer->ulSize, p_stBuffer->p_ucCopy, GL_STATIC_DRAW);    /* new memory: the card may still draw from the old */
    else if (p_stBuffer->ulLockedSize != 0)
        M_GL(BufferSubData)(GL_COPY_WRITE_BUFFER, p_stBuffer->ulLockedOffset, p_stBuffer->ulLockedSize, p_stBuffer->p_ucCopy + p_stBuffer->ulLockedOffset);
    p_stBuffer->ulLockedSize = 0;
    return TRUE;
}

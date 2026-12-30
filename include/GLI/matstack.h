#ifndef __GLI_MATSTACK_H__
#define __GLI_MATSTACK_H__

#include "MAT/matsprot.h"

struct MAT_tdstTransformation_;

extern struct MAT_tdstTransformation_* g_p_stCurrentMatrix;
#define GLI_C_lMaxMatrixInStack 100
extern struct MAT_tdstTransformation_ g_aDEF_stMatrixStack[GLI_C_lMaxMatrixInStack];
extern int g_lNbMatrixInStack;


void GLI_xInitMatrixStack( void );

#endif

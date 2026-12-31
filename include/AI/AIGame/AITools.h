#ifndef __AI_AIGAME_AITOOLS_H__
#define __AI_AIGAME_AITOOLS_H__

struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

void MAT_fn_vApplyOnVertexInlined(struct MTH3D_tdstVector_* VectDest, struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* VectA);

/* component of a vector an operator works on, 0: all */
enum tdeVectorComponent_ {
    eComponent_X = 1,
    eComponent_Y = 2,
    eComponent_Z = 3
};

#endif

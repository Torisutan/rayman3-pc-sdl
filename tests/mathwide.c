/* mathwide.c : for mathtest.c in a 64-bit program: the two functions that take a structure with pointers get it in its own size, from
 * the words of the 32-bit one and back */
#include <stddef.h>
#include <string.h>
#include "MTH/MTH_Real.h"
#include "MEC/dnmdynam.h"
#include "MEC/MecBase.h"
#include "GLI/Specif/mater_st.h"

void GLI_vInitMaterialAnimation(struct GLI_tdstMaterial_ *p_stMaterial);

#define C_lWordOfFlags 2            /* of a dynamics */
#define C_lWordOfStages 26          /* of a material */
#define C_lWordsOfStage 18

/* everything between the two pointers of the block */
void fn_vTurnAroundZAxis(float *v, float fAngle)
{
    struct DNM_stDynamics stDynamics;
    char *p = (char *)&stDynamics + offsetof(struct DNM_stDynamicsBaseBlock, ulFlags);
    size_t ulSize = offsetof(struct DNM_stDynamicsBaseBlock, m_ucNbFrame) - offsetof(struct DNM_stDynamicsBaseBlock, ulFlags);

    memset(&stDynamics, 0, sizeof(stDynamics));
    memcpy(p, v + C_lWordOfFlags, ulSize);
    MEC_vTurnAroundZAxis(&stDynamics, fAngle);
    memcpy(v + C_lWordOfFlags, p, ulSize);
}

void fn_vInitMaterialAnimation(float *v)
{
    struct GLI_tdstMaterial_ stMaterial;
    size_t ulOperator = offsetof(struct GLI_tdstMultiMaterial_, c_Operator);
    int i;

    memset(&stMaterial, 0, sizeof(stMaterial));
    for (i = 0; i < 4; i++)
        memcpy((char *)&stMaterial.a_stMultiMaterial[i] + ulOperator, v + C_lWordOfStages + i * C_lWordsOfStage + 1, (C_lWordsOfStage - 1) * sizeof(float));
    GLI_vInitMaterialAnimation(&stMaterial);
    for (i = 0; i < 4; i++)
        memcpy(v + C_lWordOfStages + i * C_lWordsOfStage + 1, (char *)&stMaterial.a_stMultiMaterial[i] + ulOperator, (C_lWordsOfStage - 1) * sizeof(float));
}

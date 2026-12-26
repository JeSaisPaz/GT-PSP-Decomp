/* GT PSP EBOOT 0x0018de44 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

void r8u_fn_0018de44(R8uV0018de44_0 * self)
{
    s32 tmp = 0;
    R8uV0018de44_2 * ptr = 0;

    for (ptr = (void *)GT_LOAD_P(void, self->f_84);
    ptr != 0;
    ptr = (void *)GT_LOAD_P(void, ptr->f_54)) {
        r8u_vcfn_0018de44_1(GT_LOAD_P(void, GT_LOAD_P(R8uV0018de44_3, ptr->f_0)->f_19c), ptr);
    }
    tmp = r8u_vcfn_0018de44_2(GT_LOAD_P(void, GT_LOAD_P(R8uV0018de44_1, self->f_0)->f_1a4), self);
    if (tmp == 0) {
        GT_STORE_P(self->f_9c , GT_LOAD_P(void, self->f_84));
    }  else {
        GT_STORE_P(self->f_9c , GT_LOAD_P(void, self->f_88));
    }
    return;
}
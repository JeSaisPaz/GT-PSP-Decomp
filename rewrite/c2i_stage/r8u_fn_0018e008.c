/* GT PSP EBOOT 0x0018e008 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

void r8u_fn_0018e008(R8uV0018e008_0 * self)
{
    s32 tmp = 0;
    R8uV0018e008_2 * ptr = 0;

    for (ptr = (void *)GT_LOAD_P(void, self->f_84);
    ptr != 0;
    ptr = (void *)GT_LOAD_P(void, ptr->f_54)) {
        r8u_vcfn_0018e008_1(GT_LOAD_P(void, GT_LOAD_P(R8uV0018e008_3, ptr->f_0)->f_1a0), ptr);
    }
    tmp = r8u_vcfn_0018e008_2(GT_LOAD_P(void, GT_LOAD_P(R8uV0018e008_1, self->f_0)->f_1a4), self);
    if (tmp == 0) {
        GT_STORE_P(self->f_9c , GT_LOAD_P(void, self->f_88));
    }  else {
        GT_STORE_P(self->f_9c , GT_LOAD_P(void, self->f_84));
    }
    self->f_a0 = self->f_94;
    return;
}
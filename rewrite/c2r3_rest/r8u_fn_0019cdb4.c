/* GT PSP EBOOT 0x0019cdb4 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

float r8u_fn_0019cdb4(R8uV0019cdb4_0 * self)
{
    s32 tmp = 0;

    if ((char)self->f_8c == '\0') {
        tmp = self->f_a4;
    }  else {
        tmp = r8u_vcfn_0019cdb4_1(GT_LOAD_P(void, GT_LOAD_P(R8uV0019cdb4_1, self->f_0)->f_1c8), self);
        tmp = (tmp - self->f_a4) + -1;
    }
    return *(float *)(void *)((u8 *)(GT_LOAD_P(void, self->f_a8)) + ((tmp * 0x28) + (0x20)));
}
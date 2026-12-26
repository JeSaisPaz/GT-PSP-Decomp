/* GT PSP EBOOT 0x0019cb28 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

float r8u_fn_0019cb28(R8uV0019cb28_0 * self)
{
    s32 tmp = 0;

    if ((char)self->f_8c == '\0') {
        tmp = self->f_a4;
    }  else {
        tmp = r8u_vcfn_0019cb28_1(GT_LOAD_P(void, GT_LOAD_P(R8uV0019cb28_1, self->f_0)->f_1c8), self);
        tmp = (tmp - self->f_a4) + -1;
    }
    return *(float *)(void *)((u8 *)(GT_LOAD_P(void, self->f_a8)) + ((tmp * 0x28) + (0x24)));
}
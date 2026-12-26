/* GT PSP EBOOT 0x001a4eb0 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_001a4ea8(void * p0);

void r8u_fn_001a4eb0(R8uV001a4eb0_0 * self)
{
    s32 tmp = 0;

    tmp = r8u_call_001a4ea8(self);
    if (tmp == 0) {
        return;
    }
    tmp = self->f_5c + -1;
    self->f_5c = tmp;
    if (tmp < 0) {
        r8u_vcfn_001a4eb0_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001a4eb0_1, self->f_0)->f_140), self);
        return;
    }
    r8u_vcfn_001a4eb0_2(GT_LOAD_P(void, GT_LOAD_P(R8uV001a4eb0_1, self->f_0)->f_144), self, (void *)(GT_LOAD_P(u8, self->f_58) + tmp * 0x10));
    return;
}
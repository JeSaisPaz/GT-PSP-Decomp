/* GT PSP EBOOT 0x001a4f34 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_001a4ea8(void * p0);

void r8u_fn_001a4f34(R8uV001a4f34_1 * self)
{
    R8uV001a4f34_0 * tmp = 0;
    s32 tmp2 = 0;

    tmp2 = r8u_call_001a4ea8(self);
    if (tmp2 != 0) {
        if (self->f_5c < 0) {
            r8u_vcfn_001a4f34_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001a4f34_2, self->f_0)->f_140), self);
            return;
        }
        tmp2 = self->f_58 + self->f_5c * 0x10;
        if ((0.0f < tmp->f_8) && (0.0f < tmp->f_c)) {
            r8u_vcfn_001a4f34_2(GT_LOAD_P(void, GT_LOAD_P(R8uV001a4f34_2, self->f_0)->f_13c), self);
            r8u_vcfn_001a4f34_3(GT_LOAD_P(void, GT_LOAD_P(R8uV001a4f34_2, self->f_0)->f_144), self, self->f_58 + self->f_5c * 0x10);
            return;
        }
    }
    return;
}
/* GT PSP EBOOT 0x001a55d0 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_00164a38(u32 p0);
extern void * r8u_call_001a55d0(u32 p0);

void * r8u_fn_001a55d0(R8uV001a55d0_0 * self)
{
    s32 tmp = 0;
    s32 * ptr = 0;

    if (((self->f_e0) & 0x1000000U) == 0) {
        tmp = r8u_vcfn_001a55d0_1(GT_LOAD_P(void, GT_LOAD_P(R8uV001a55d0_1, self->f_0)->f_19c), self);
        if (tmp == 0) {
            self = 0;
        }  else {
            tmp = self->f_f4;
            if (tmp == 0) {
                self = 0;
            }  else {
                do {
                    ptr = (void *)r8u_call_001a55d0(tmp);
                    if (ptr != 0) {
                        return ptr;
                    }
                    tmp = r8u_call_00164a38(tmp);
                }  while (tmp != 0);
                self = 0;
            }
        }
    }
    return self;
}
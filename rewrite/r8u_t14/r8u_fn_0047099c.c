/* GT PSP EBOOT 0x0047099c - translated from EBOOT decompilation */
#include "r8u_t14.h"

extern void * r8u_call_0047088c(u32 p0, u32 p1, u32 p2);

void *r8u_fn_0047099c(R8uV0047099c_0 * self, s32 value2, s32 value3, u32 value4)
{
    void * tmp;

    tmp = r8u_call_0047088c(value2,value3 + value2,value4);
    GT_STORE_P(self->f_0 , tmp);
    return tmp;
}
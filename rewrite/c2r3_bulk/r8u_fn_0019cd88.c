/* GT PSP EBOOT 0x0019cd88 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern u32 r8u_call_003f0814(void * p0, u32 p1);

void r8u_fn_0019cd88(R8uV0019cd88_0 * value, s32 value2)
{
    if (value2 < 0) {
        return;
    }
    r8u_call_003f0814((void *)(((u8 *)value)+ 0xa8),value->f_a8 + value2 * 0x28);
    return;
}
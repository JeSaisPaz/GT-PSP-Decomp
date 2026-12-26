/* GT PSP EBOOT 0x001a1314 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_003f338c(void * p0, u32 p1);

void r8u_fn_001a1314(R8uV001a1314_0 * value)
{
    r8u_call_003f338c((void *)(((u8 *)value)+ 0x154),value->f_15c);
    GT_STORE_P(value->f_164 , (void *)(((u8 *)value)+ 0x158));
    value->f_168 = 0;
    GT_STORE_P(value->f_160 , (void *)(((u8 *)value)+ 0x158));
    value->f_15c = 0;
    return;
}
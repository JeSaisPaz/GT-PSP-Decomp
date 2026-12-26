/* GT PSP EBOOT 0x001a16e0 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void r8u_call_003f3980(void * p0, u32 p1);

void r8u_fn_001a16e0(R8uV001a16e0_0 * value)
{
    r8u_call_003f3980((void *)(((u8 *)value)+ 0x16c),value->f_174);
    GT_STORE_P(value->f_17c , (void *)(((u8 *)value)+ 0x170));
    value->f_180 = 0;
    GT_STORE_P(value->f_178 , (void *)(((u8 *)value)+ 0x170));
    value->f_174 = 0;
    return;
}
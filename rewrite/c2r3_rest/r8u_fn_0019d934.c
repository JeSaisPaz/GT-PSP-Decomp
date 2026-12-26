/* GT PSP EBOOT 0x0019d934 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001d4974(u32 p0, u32 p1);
extern void * r8u_call_003f0cf0(u32 p0, u32 p1);

void r8u_fn_0019d934(s32 value, s32 value2)
{
    r8u_call_001d4974(value, value2);
    if ((value2 == 0) || (value + 0xa8 == value2 + 0xa8)) {
        return;
    }
    r8u_call_003f0cf0(value + 0xa8,value2 + 0xa8);
    return;
}
/* GT PSP EBOOT 0x0046ec44 - translated from EBOOT decompilation */
#include "r8u_t14.h"

extern void r8u_call_00358450(u32 p0, u32 p1);

u32 r8u_fn_0046ec44(u32 value, s32 value2)
{
    r8u_call_00358450(value,value2 + 0x1c);
    return value;
}
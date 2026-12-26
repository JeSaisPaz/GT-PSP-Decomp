/* GT PSP EBOOT 0x00475238 - translated from EBOOT decompilation */
#include "r8u_t15.h"

extern u32 r8u_call_0035d534(u32 p0);

u32 r8u_fn_00475238(s32 value)
{
    u8 tmp;

    tmp = r8u_call_0035d534(value + 0x28);
    return (u8) (tmp);
}
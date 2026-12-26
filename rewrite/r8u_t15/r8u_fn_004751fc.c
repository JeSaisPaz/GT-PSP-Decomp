/* GT PSP EBOOT 0x004751fc - translated from EBOOT decompilation */
#include "r8u_t15.h"

extern u32 r8u_call_0035d534(u32 p0);

u32 r8u_fn_004751fc(s32 value)
{
    u8 tmp;

    tmp = r8u_call_0035d534(value + 0x28);
    return (u8) (tmp);
}
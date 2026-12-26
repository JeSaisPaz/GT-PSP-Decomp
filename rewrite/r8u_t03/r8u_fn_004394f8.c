/* GT PSP EBOOT 0x004394f8 - translated from EBOOT decompilation */
#include "r8u_t03.h"

extern void r8u_call_00360654(u32 p0);

void r8u_fn_004394f8(u32 value, s32 value2)
{
    (void)value;

    if (value2 == 0) {
        return;
    }
    r8u_call_00360654(value2);
    return;
}
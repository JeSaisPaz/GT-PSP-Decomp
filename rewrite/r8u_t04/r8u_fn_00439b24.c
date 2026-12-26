/* GT PSP EBOOT 0x00439b24 - translated from EBOOT decompilation */
#include "r8u_t04.h"

extern void r8u_call_002d2950(u32 p0);
extern void r8u_call_00360654(u32 p0);

void r8u_fn_00439b24(u32 value, s32 value2)
{
    (void)value;

    if (value2 == 0) {
        return;
    }
    r8u_call_002d2950(value2);
    r8u_call_00360654(value2);
    return;
}
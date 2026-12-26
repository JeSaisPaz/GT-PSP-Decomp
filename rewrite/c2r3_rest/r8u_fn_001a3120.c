/* GT PSP EBOOT 0x001a3120 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_001a2ea4(u32 p0);
extern u32 r8u_call_001a2f38(u32 p0);
extern u32 r8u_call_001a30d4(u32 p0);

u32 r8u_fn_001a3120(u32 value)
{
    s32 tmp = 0;

    tmp = r8u_call_001a30d4(value);
    if (((tmp == 0) || (tmp = r8u_call_001a2ea4(value), tmp == 3)) || (tmp = r8u_call_001a2f38(value), tmp == 2)) {
        return 0;
    }
    return 1;
}
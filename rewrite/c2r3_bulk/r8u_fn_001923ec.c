/* GT PSP EBOOT 0x001923ec - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern u32 r8u_call_0019239c(u32 p0);
extern void r8u_call_00316844(void);
extern u32 r8u_call_003559e0(u32 p0);

u32 r8u_fn_001923ec(u32 value)
{
    s32 tmp = 0;

    while (tmp = r8u_call_0019239c(value), tmp != 2) {
        r8u_call_00316844();
        r8u_call_003559e0(1);
    }
    return tmp;
}
/* GT PSP EBOOT 0x001a490c - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern u32 r8u_call_00174080(u32 p0, u32 p1, u32 p2);

u32 r8u_fn_001a490c(u32 value, u32 value2, u32 value3, u32 value4)
{
    (void)value2;

    return r8u_call_00174080(value,value3,value4);
}
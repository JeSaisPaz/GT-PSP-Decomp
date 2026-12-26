/* GT PSP EBOOT 0x0045489c - translated from EBOOT decompilation */
#include "r8u_t11.h"

extern void * r8u_call_00375a88(u32 p0, u32 p1, u32 p2);

s32 r8u_fn_0045489c(u32 value, s32 value2, s32 value3, u32 value4)
{
    (void)value;

    r8u_call_00375a88(value4,value2,value3 - value2);
    return value3;
}
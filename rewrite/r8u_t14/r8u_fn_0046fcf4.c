/* GT PSP EBOOT 0x0046fcf4 - translated from EBOOT decompilation */
#include "r8u_t14.h"

extern u32 r8u_call_00331f60(u32 p0);
extern u32 r8u_call_0046f920(u32 p0, u32 p1, u32 p2, u32 p3);

u32 r8u_fn_0046fcf4(u32 value, u32 value2, u32 value3)
{
    u32 tmp;

    tmp = r8u_call_00331f60(value2);
    return r8u_call_0046f920(value,value2,value3,tmp);
}
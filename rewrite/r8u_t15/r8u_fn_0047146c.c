/* GT PSP EBOOT 0x0047146c - translated from EBOOT decompilation */
#include "r8u_t15.h"

extern u32 r8u_call_00331f60(u32 p0);
extern void * r8u_call_004712bc(u32 p0, u32 p1, u32 p2, u32 p3);

void *r8u_fn_0047146c(u32 value, u32 value2, u32 value3)
{
    u32 tmp;

    tmp = r8u_call_00331f60(value3);
    return r8u_call_004712bc(value,value2,value3,tmp);
}
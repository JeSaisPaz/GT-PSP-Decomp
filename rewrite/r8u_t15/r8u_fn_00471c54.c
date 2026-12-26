/* GT PSP EBOOT 0x00471c54 - translated from EBOOT decompilation */
#include "r8u_t15.h"

extern u32 r8u_call_00331f60(u32 p0);
extern void * r8u_call_00471af8(u32 p0, u32 p1, u32 p2);

void *r8u_fn_00471c54(u32 value, u32 value2)
{
    u32 tmp;

    tmp = r8u_call_00331f60(value2);
    return r8u_call_00471af8(value,value2,tmp);
}
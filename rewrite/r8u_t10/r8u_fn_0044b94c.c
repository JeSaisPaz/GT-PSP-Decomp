/* GT PSP EBOOT 0x0044b94c - translated from EBOOT decompilation */
#include "r8u_t10.h"

extern void * r8u_call_0044b79c(u32 p0, void * p1);

void *r8u_fn_0044b94c(R8uV0044b94c_0 * value, R8uV0044b94c_1 * other, u32 value3)
{
    other->f_0 = value->f_14 ^ 1;
    return r8u_call_0044b79c(value3,(void *)(((u8 *)value)+ 8));
}
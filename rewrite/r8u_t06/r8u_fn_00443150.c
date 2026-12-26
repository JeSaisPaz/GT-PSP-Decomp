/* GT PSP EBOOT 0x00443150 - translated from EBOOT decompilation */
#include "r8u_t06.h"

extern void * r8u_call_00375bac(u32 p0, u32 p1, u32 p2);

s32 r8u_fn_00443150(R8uV00443150_0 * value, s32 value2)
{
    s32 tmp;
    s32 tmp2;

    tmp = value2 + 4;
    tmp2 = value->f_4;
    if (tmp != tmp2) {
        r8u_call_00375bac(value2,tmp,tmp2 - tmp);
        tmp2 = value->f_4;
    }
    value->f_4 = tmp2 + -4;
    return value2;
}
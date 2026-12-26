/* GT PSP EBOOT 0x0046b530 - translated from EBOOT decompilation */
#include "r8u_t13.h"

extern u32 r8u_call_00375698(u32 p0);

u32 r8u_fn_0046b530(R8uV0046b530_0 * value)
{
    u32 tmp;

    tmp = r8u_call_00375698(value->f_20);
    value->f_24 = tmp;
    return tmp;
}
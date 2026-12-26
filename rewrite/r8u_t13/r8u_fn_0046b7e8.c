/* GT PSP EBOOT 0x0046b7e8 - translated from EBOOT decompilation */
#include "r8u_t13.h"

extern u32 r8u_call_00375698(u32 p0);
extern u32 r8u_call_0037af8c(u32 p0, u32 p1);

u32 r8u_fn_0046b7e8(R8uV0046b7e8_0 * value)
{
    u32 tmp;

    tmp = r8u_call_00375698(value->f_20);
    return r8u_call_0037af8c(tmp,value->f_20);
}
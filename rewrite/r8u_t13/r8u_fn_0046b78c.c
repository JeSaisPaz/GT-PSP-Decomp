/* GT PSP EBOOT 0x0046b78c - translated from EBOOT decompilation */
#include "r8u_t13.h"

extern u32 r8u_call_0037af8c(u32 p0, u32 p1);

u32 r8u_fn_0046b78c(R8uV0046b78c_0 * value, s32 value2)
{
    u32 tmp;

    if ((value2 == -1) && (value2 = value->f_24, value2 == -1)) {
        tmp = 0xffffffff;
    }  else {
        tmp = r8u_call_0037af8c(value2,value->f_20);
    }
    value->f_24 = 0xffffffff;
    return tmp;
}
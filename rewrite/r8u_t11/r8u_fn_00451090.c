/* GT PSP EBOOT 0x00451090 - translated from EBOOT decompilation */
#include "r8u_t11.h"

extern u32 r8u_call_0045077c(void * p0, u32 p1);

s32 r8u_fn_00451090(R8uV00451090_0 * value, u8 value2)
{
    s8 tmp;
    u8 tmp2;

    if (value->f_75 == '\0') {
        tmp2 = r8u_call_0045077c(value,0x20);
        value->f_75 = 1;
        value->f_74 = tmp2;
    }
    tmp = ((s8) value->f_74);
    value->f_74 = value2;
    return (s32)tmp;
}
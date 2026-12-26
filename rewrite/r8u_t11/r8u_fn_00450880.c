/* GT PSP EBOOT 0x00450880 - translated from EBOOT decompilation */
#include "r8u_t11.h"

extern u32 r8u_call_0045077c(void * p0, u32 p1);

s32 r8u_fn_00450880(R8uV00450880_0 * value)
{
    u8 tmp;

    if (value->f_75 == '\0') {
        tmp = r8u_call_0045077c(value,0x20);
        value->f_75 = 1;
        value->f_74 = tmp;
    }
    return (s32)value->f_74;
}
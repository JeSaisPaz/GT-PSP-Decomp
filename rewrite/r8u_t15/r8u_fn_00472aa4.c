/* GT PSP EBOOT 0x00472aa4 - translated from EBOOT decompilation */
#include "r8u_t15.h"

extern u32 r8u_call_0036061c(u32 p0);

void r8u_fn_00472aa4(R8uV00472aa4_0 * value)
{
    u32 tmp;

    if ((value->f_80 == '\0') && (value->f_78 == 0)) {
        tmp = r8u_call_0036061c(value->f_7c);
        value->f_80 = 1;
        value->f_78 = tmp;
        return;
    }
    return;
}
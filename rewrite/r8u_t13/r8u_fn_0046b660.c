/* GT PSP EBOOT 0x0046b660 - translated from EBOOT decompilation */
#include "r8u_t13.h"

extern u32 r8u_call_0037407c(u32 p0);
extern u32 r8u_call_00376340(u32 p0, u32 p1);

u32 r8u_fn_0046b660(R8uV0046b660_0 * value, s32 value2)
{
    u32 tmp;
    s32 tmp2;

    if (value2 != -1) {
        tmp = r8u_call_00376340(value2,value->f_20);
        return tmp;
    }
    tmp2 = r8u_call_0037407c(value->f_20);
    tmp = 0xffffffff;
    if (tmp2 == 0) {
        tmp = 0;
    }
    return tmp;
}
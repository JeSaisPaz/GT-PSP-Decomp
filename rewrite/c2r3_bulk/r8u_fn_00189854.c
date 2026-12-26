/* GT PSP EBOOT 0x00189854 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

u32 r8u_fn_00189854(R8uV00189854_0 * value, s32 value2)
{
    s32 tmp = 0;
    s32 tmp2 = 0;
    u32 tmp3 = 0;

    tmp2 = value->f_4bc;
    tmp3 = 0;
    tmp = (value->f_4a8 - tmp2) - value->f_4ac;
    if (0 < tmp) {
        if (value2 < tmp) {
            value->f_4bc = tmp2 + value2;
        }  else {
            value->f_4bc = tmp2 + tmp;
        }
        tmp3 = 1;
        value->f_4c0 = 1;
    }
    return tmp3;
}
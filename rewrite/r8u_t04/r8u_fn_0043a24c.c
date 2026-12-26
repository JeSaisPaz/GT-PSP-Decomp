/* GT PSP EBOOT 0x0043a24c - translated from EBOOT decompilation */
#include "r8u_t04.h"

u32 r8u_fn_0043a24c(R8uV0043a24c_0 * value, u32 value2)
{
    u32 tmp;
    u32 tmp2;
    u32 tmp3;

    tmp2 =( value->f_4 + 3U) & 0xfffffffc;
    tmp3 = 0xffffffff;
    if ((tmp2 <= value2) && (tmp2 = value2 - tmp2, value2 < (u32)(value->f_4 + value->f_8))) {
        tmp =( value->f_c + 3U) & 0xfffffffc;
        tmp3 = 0xffffffff;
        if (tmp != 0 && tmp2 % tmp == 0) {
            tmp3 = tmp2 / tmp;
        }
    }
    return tmp3;
}
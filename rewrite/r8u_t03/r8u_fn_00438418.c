/* GT PSP EBOOT 0x00438418 - translated from EBOOT decompilation */
#include "r8u_t03.h"
#include "../include/gt_div.h"

u32 r8u_fn_00438418(R8uV00438418_0 * value, u32 value2)
{
    u32 tmp;
    u32 tmp2;
    u32 tmp3;

    tmp2 =( value->f_4 + 0x7fU) & 0xffffff80;
    tmp3 = 0xffffffff;
    if ((tmp2 <= value2) && (tmp2 = value2 - tmp2, value2 < (u32)(value->f_4 + value->f_8))) {
        tmp =( value->f_c + 0x7fU) & 0xffffff80;
        tmp3 = 0xffffffff;
        if (gt_urem(tmp2, tmp) == 0) {
            tmp3 = gt_udiv(tmp2, tmp);
        }
    }
    return tmp3;
}
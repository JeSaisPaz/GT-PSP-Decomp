/* GT PSP EBOOT 0x0042c29c - translated from EBOOT decompilation */
#include "r8u_t01.h"

s32 r8u_fn_0042c29c(R8uV0042c29c_0 * self, u32 value2, u32 value3, u32 value4)
{
    int tmp;
    s32 tmp2;
    u32 tmp3;
    u32 tmp4;
    u32 tmp5;
    u32 tmp6;
    u32 tmp7;

    (void)value2;

    tmp5 = self->f_4;
    tmp3 = value3 >> 0x1e | value4 << 2;
    tmp4 = self->f_0;
    tmp6 = value3 >> 0x1f | value4 << 1;
    if ((tmp5 < tmp3) || ((tmp7 = tmp4 + value3 * -4, tmp5 == tmp3 && (tmp4 < value3 * 4)))) {
        tmp2 = 0;
    }  else {
        tmp5 = (tmp5 - tmp3) - (u32)(tmp4 < tmp7);
        if ((tmp5 < tmp3) || ((tmp5 == tmp3 && (tmp7 < value3 * 4)))) {
            tmp2 = 4;
            tmp4 = tmp7;
        }  else {
            tmp4 = tmp7 + value3 * -4;
            tmp5 = (tmp5 - tmp3) - (u32)(tmp7 < tmp4);
            tmp2 = 8;
        }
    }
    tmp = tmp5 < value4;
    tmp3 = tmp4;
    if ((tmp6 <= tmp5) && ((tmp5 != tmp6 || (tmp = tmp5 < value4, value3 * 2 <= tmp4)))) {
        tmp3 = tmp4 + value3 * -2;
        tmp5 = (tmp5 - tmp6) - (u32)(tmp4 < tmp3);
        tmp2 = tmp2 + 2;
        tmp = tmp5 < value4;
    }
    tmp4 = tmp3;
    if ((!tmp) && ((tmp5 != value4 || (value3 <= tmp3)))) {
        tmp4 = tmp3 - value3;
        tmp5 = (tmp5 - value4) - (u32)(tmp3 < tmp4);
        tmp2 = tmp2 + 1;
    }
    self->f_0 = tmp4;
    self->f_4 = tmp5;
    return tmp2;
}
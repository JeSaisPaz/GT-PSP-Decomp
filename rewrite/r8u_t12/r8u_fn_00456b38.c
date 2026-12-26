/* GT PSP EBOOT 0x00456b38 - translated from EBOOT decompilation */
#include "r8u_t12.h"

u32 r8u_fn_00456b38(u32 value, R8uV00456b38_0 * other, R8uV00456b38_0 * third)
{
    s8 tmp;
    u32 tmp2;

    (void)value;

    tmp2 = 0;
    if (other < third) {
        tmp2 = 0;
        do {
            tmp = other->f_0;
            other = (void *)(((s8 *)other)+ 1);
            tmp2 = (s32)tmp + (tmp2 >> 0x19) + tmp2 * 0x80;
        }  while (other != third);
    }
    return tmp2;
}
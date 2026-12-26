/* GT PSP EBOOT 0x004383c8 - translated from EBOOT decompilation */
#include "r8u_t03.h"

u32 r8u_fn_004383c8(R8uV004383c8_0 * value, s32 value2)
{
    u32 tmp;

    if ((value2 < 0) || (tmp = ((value->f_4 + 0x7fU) & 0xffffff80) + value2 * ((value->f_c + 0x7fU) & 0xffffff80), (u32)(value->f_4 + value->f_8) <= tmp)) {
        tmp = 0;
    }
    return tmp;
}
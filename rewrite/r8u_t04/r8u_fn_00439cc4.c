/* GT PSP EBOOT 0x00439cc4 - translated from EBOOT decompilation */
#include "r8u_t04.h"

u32 r8u_fn_00439cc4(R8uV00439cc4_0 * value, s32 value2)
{
    u32 tmp;

    if ((value2 < 0) || (tmp = ((value->f_4 + 3U) & 0xfffffffc) + value2 * ((value->f_c + 3U) & 0xfffffffc), (u32)(value->f_4 + value->f_8) <= tmp)) {
        tmp = 0;
    }
    return tmp;
}
/* GT PSP EBOOT 0x0043bd78 - translated from EBOOT decompilation */
#include "r8u_t04.h"

extern u32 r8u_call_0043bc14(u32 p0, u32 p1, void * p2);

s32 r8u_fn_0043bd78(s32 value, s32 value2, u32 value3, u32 value4)
{
    s32 tmp;
    s32 tmp2;
    u32 key[2] = { 0 };


    tmp2 = value + value2 * 8;
    if ((value == 0) || (key[0] = value4, key[1] = value3, tmp = r8u_call_0043bc14(value,tmp2,key), tmp2 == tmp)) {
        return 0;
    }
    return tmp;
}
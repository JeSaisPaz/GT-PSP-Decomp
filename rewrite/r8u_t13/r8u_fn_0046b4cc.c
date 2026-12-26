/* GT PSP EBOOT 0x0046b4cc - translated from EBOOT decompilation */
#include "r8u_t13.h"

extern u32 r8u_call_00375618(u32 p0, u32 p1, u32 p2, u32 p3);

u32 r8u_fn_0046b4cc(R8uV0046b4cc_0 * value, u32 value2, u32 value3)
{
    return r8u_call_00375618(value2,1,value3,value->f_20);
}
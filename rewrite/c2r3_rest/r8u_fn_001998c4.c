/* GT PSP EBOOT 0x001998c4 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001a7114(u32 p0, u32 p1);
extern void r8u_call_001fe244(void * p0, u32);

void r8u_fn_001998c4(R8uV001998c4_0 * value, u32 value2)
{
    value->f_15c = 0;
    value->f_13c =( value->f_13c) & 0xfffffff7;
    value->f_158 = 0;
    value->f_154 = 0;
    r8u_call_001fe244(value, value2);
    r8u_call_001a7114(value2,0);
    return;
}
/* GT PSP EBOOT 0x0043b598 - translated from EBOOT decompilation */
#include "r8u_t04.h"

extern void * r8u_call_00375bac(u32 p0, u32 p1, u32 p2);
extern void r8u_call_0043b588(u32 p0, u32 p1, void * p2);

s32 r8u_fn_0043b598(R8uV0043b598_0 * value, s32 value2, s32 value3)
{
    s32 tmp;
    u8 ptr[16];

    tmp = value->f_4 - value3;
    r8u_call_00375bac(value2,value3,tmp);
    r8u_call_0043b588(tmp + value2,value->f_4,ptr);
    value->f_4 = value->f_4 - ((value3 - value2) & 0xfffffffcU);
    return value2;
}
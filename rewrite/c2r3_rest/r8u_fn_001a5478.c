/* GT PSP EBOOT 0x001a5478 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_001a4b20(u32 p0);
extern void r8u_call_00249b18(u32 p0, u32 p1, u32 p2);
extern u32 r8u_scalar_004f28e8;

void r8u_fn_001a5478(u32 value, R8uV001a5478_0 * other)
{
    u32 tmp = 0;
    u32 tmp2 = 0;
    u32 tmp3 = 0;

    tmp = r8u_scalar_004f28e8;
    tmp3 = other->f_0;
    tmp2 = r8u_call_001a4b20(value);
    r8u_call_00249b18(tmp,tmp3,tmp2);
    return;
}
/* GT PSP EBOOT 0x001a33b8 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_001a317c(void * p0);
extern void r8u_call_001a49a0(u32 p0, u32 p1);

void r8u_fn_001a33b8(R8uV001a33b8_0 * value, u32 value2)
{
    s32 tmp = 0;

    tmp = r8u_call_001a317c(value);
    if ((tmp == 0) || (value->f_38 == 3)) {
        return;
    }
    r8u_call_001a49a0(value2,tmp);
    return;
}
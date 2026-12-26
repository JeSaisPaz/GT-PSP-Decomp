/* GT PSP EBOOT 0x001a4920 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u64 r8u_call_0036b37c(float p0);

void r8u_fn_001a4920(float value, R8uV001a4920_0 * value2)
{
    u64 tmp = 0;

    tmp = r8u_call_0036b37c(value * 60.0f);
    value2->f_108 = tmp + value2->f_108;
    return;
}
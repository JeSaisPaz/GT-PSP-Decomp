/* GT PSP EBOOT 0x001a1360 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0019f0d4(void * p0);
extern void r8u_call_001a0db8(void * p0);
extern void r8u_call_001a1314(void * p0);

void r8u_fn_001a1360(R8uV001a1360_0 * value)
{
    if (((value->f_138) & 1) == 0) {
        r8u_call_001a1314(value);
        r8u_call_0019f0d4(value);
        r8u_call_001a0db8(value);
        value->f_138 = value->f_138 | 1;
    }
    return;
}
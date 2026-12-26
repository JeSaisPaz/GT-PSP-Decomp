/* GT PSP EBOOT 0x001a13fc - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_0019f01c(void * p0, u32 p1);
extern void r8u_call_0019f0d4(void * p0);
extern void r8u_call_001a1314(void * p0);
extern void r8u_call_001fe244(void * p0, u32);

void r8u_fn_001a13fc(R8uV001a13fc_0 * value, u32 value2)
{
    r8u_call_001fe244(value, value2);
    if (((value->f_138) & 5) == 0) {
        r8u_call_0019f0d4(value);
    }
    r8u_call_001a1314(value);
    r8u_call_0019f01c(value,0);
    value->f_14c = 0;
    return;
}
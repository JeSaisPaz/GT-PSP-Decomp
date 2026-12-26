/* GT PSP EBOOT 0x0018f2b4 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_002090cc(void * p0, void * p1);

void r8u_fn_0018f2b4(R8uV0018f2b4_0 * value, R8uV0018f2b4_0 * value2)
{
    u8 tmp = 0;
    u32 tmp2 = 0;

    r8u_call_002090cc(value, value2);
    if (value2 != 0) {
        tmp = value2->f_124;
        tmp2 = value2->f_128;
        value->f_134 = value2->f_134;
        value->f_124 = tmp;
        value->f_128 = tmp2;
    }
    return;
}
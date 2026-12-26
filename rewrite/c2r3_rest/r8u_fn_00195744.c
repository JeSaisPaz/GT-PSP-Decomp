/* GT PSP EBOOT 0x00195744 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_002090cc(void * p0, void * p1);

void r8u_fn_00195744(R8uV00195744_0 * value, R8uV00195744_0 * value2)
{
    r8u_call_002090cc(value, value2);
    if (value2 != 0) {
        value->f_120 = value2->f_120;
    }
    return;
}
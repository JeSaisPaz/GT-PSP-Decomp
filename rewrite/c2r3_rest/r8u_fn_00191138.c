/* GT PSP EBOOT 0x00191138 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001fd3d8(void * p0, void * p1);

void r8u_fn_00191138(R8uV00191138_0 * value, R8uV00191138_0 * value2)
{
    u32 tmp = 0;
    u32 tmp2 = 0;

    r8u_call_001fd3d8(value, value2);
    if (value2 != 0) {
        tmp = value2->f_120;
        tmp2 = value2->f_124;
        value->f_128 = value2->f_128;
        value->f_120 = tmp;
        value->f_124 = tmp2;
    }
    return;
}
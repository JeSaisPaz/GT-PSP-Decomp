/* GT PSP EBOOT 0x00196a68 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001fd3d8(void * p0, void * p1);

void r8u_fn_00196a68(R8uV00196a68_0 * value, R8uV00196a68_0 * value2)
{
    u16 tmp = 0;
    u16 tmp2 = 0;
    u16 tmp3 = 0;
    u16 tmp4 = 0;
    u16 tmp5 = 0;

    r8u_call_001fd3d8(value, value2);
    if (value2 != 0) {
        tmp = value2->f_120;
        tmp2 = value2->f_122;
        tmp3 = value2->f_124;
        tmp4 = value2->f_126;
        tmp5 = value2->f_128;
        value->f_12a = value2->f_12a;
        value->f_120 = tmp;
        value->f_122 = tmp2;
        value->f_124 = tmp3;
        value->f_126 = tmp4;
        value->f_128 = tmp5;
    }
    return;
}
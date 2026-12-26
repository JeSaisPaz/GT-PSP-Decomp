/* GT PSP EBOOT 0x00191ee4 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001fd3d8(void * p0, void * p1);

void r8u_fn_00191ee4(R8uV00191ee4_0 * value, R8uV00191ee4_0 * value2)
{
    u32 tmp = 0;
    u32 tmp2 = 0;
    u32 tmp3 = 0;
    u32 tmp4 = 0;

    r8u_call_001fd3d8(value, value2);
    if (value2 != 0) {
        tmp4 = value2->f_124;
        tmp3 = value2->f_128;
        value->f_120 = value2->f_120;
        value->f_124 = tmp4;
        value->f_128 = tmp3;
        tmp2 = value->f_12c;
        tmp =( value2->f_12c) & 1;
        value->f_12c =(tmp2 & 0xfffffffe)| tmp;
        value->f_12c =(tmp2 & 0xfffffffc)|(tmp |(( value2->f_12c) & 2));
    }
    return;
}
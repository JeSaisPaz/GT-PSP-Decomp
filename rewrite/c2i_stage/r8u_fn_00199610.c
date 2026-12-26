/* GT PSP EBOOT 0x00199610 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_002090cc(void * p0, void * p1);

void r8u_fn_00199610(R8uV00199610_0 * value, R8uV00199610_0 * value2)
{
    u32 tmp = 0;
    u32 tmp2 = 0;
    u32 tmp3 = 0;
    u32 tmp4 = 0;
    u32 tmp5 = 0;
    u32 tmp6 = 0;

    r8u_call_002090cc(value, value2);
    if (value2 != 0) {
        tmp2 = value->f_13c;
        tmp =( value2->f_13c) & 1;
        value->f_13c =(tmp2 & 0xfffffffe)| tmp;
        value->f_13c =(tmp2 & 0xfffffffc)|(tmp |(( value2->f_13c) & 2));
        tmp3 = value2->f_120;
        tmp5 = value2->f_124;
        tmp4 = value2->f_128;
        tmp6 = value2->f_134;
        value->f_138 = value2->f_138;
        value->f_120 = tmp3;
        value->f_124 = tmp5;
        value->f_128 = tmp4;
        value->f_134 = tmp6;
    }
    return;
}
/* GT PSP EBOOT 0x00185060 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_00166bf4(float p0, float p1, void * p2);

void r8u_fn_00185060(float value, float value2, R8uV00185060_0 * value3)
{
    r8u_call_00166bf4(value, value2, value3);
    value3->f_1b4 = 1;
    value2 = value2 * value3->f_134;
    value = value * value3->f_130;
    value3->f_1b0 = value2;
    value3->f_1ac = value;
    value3->f_130 = value;
    value3->f_134 = value2;
    return;
}
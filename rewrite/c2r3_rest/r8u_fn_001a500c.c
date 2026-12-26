/* GT PSP EBOOT 0x001a500c - VFPU q/p vector interpolation */
#include "c2r3_rest.h"

void r8u_fn_001a500c(float value, float value2, R8uV001a500c_0 * third, R8uV001a500c_1 * fourth)
{
    float a0 = fourth->f_0;
    float a1 = fourth->f_4;
    float a2 = fourth->f_18;
    float a3 = fourth->f_1c;
    float d0 = fourth->f_8 - a0;
    float d1 = fourth->f_c - a1;
    float d2 = fourth->f_10 - a2;
    float d3 = fourth->f_14 - a3;
    float r0;
    float r1;
    float r2;
    float r3;
    float out0;
    float out1;

    d0 = d0 * value;
    d1 = d1 * value;
    d2 = d2 * value;
    d3 = d3 * value;
    r0 = a0 + d0;
    r1 = a1 + d1;
    r2 = a2 + d2;
    r3 = a3 + d3;
    out0 = r2 - r0;
    out1 = r3 - r1;
    out0 = out0 * value2;
    out1 = out1 * value2;
    out0 = r0 + out0;
    out1 = r1 + out1;
    third->f_0 = out0;
    third->f_4 = out1;
    return;
}

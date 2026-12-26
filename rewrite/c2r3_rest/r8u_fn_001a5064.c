/* GT PSP EBOOT 0x001a5064 - VFPU four-lane vector interpolation */
#include "c2r3_rest.h"

void r8u_fn_001a5064(float value, float value2, R8uV001a5064_0 * third, R8uV001a5064_0 * fourth)
{
    float r0;
    float r1;
    float r2;
    float r3;
    float q0;
    float q1;
    float q2;
    float q3;
    float a;
    float b;

    a = fourth->f_0;
    b = fourth->f_10 - a;
    b = b * value;
    r0 = a + b;
    a = fourth->f_4;
    b = fourth->f_14 - a;
    b = b * value;
    r1 = a + b;
    a = fourth->f_8;
    b = fourth->f_18 - a;
    b = b * value;
    r2 = a + b;
    a = fourth->f_c;
    b = fourth->f_1c - a;
    b = b * value;
    r3 = a + b;
    a = fourth->f_30;
    b = fourth->f_20 - a;
    b = b * value;
    q0 = a + b;
    a = fourth->f_34;
    b = fourth->f_24 - a;
    b = b * value;
    q1 = a + b;
    a = fourth->f_38;
    b = fourth->f_28 - a;
    b = b * value;
    q2 = a + b;
    a = fourth->f_3c;
    b = fourth->f_2c - a;
    b = b * value;
    q3 = a + b;
    a = q0 - r0;
    a = a * value2;
    third->f_0 = r0 + a;
    a = q1 - r1;
    a = a * value2;
    third->f_4 = r1 + a;
    a = q2 - r2;
    a = a * value2;
    third->f_8 = r2 + a;
    a = q3 - r3;
    a = a * value2;
    third->f_c = r3 + a;
    return;
}

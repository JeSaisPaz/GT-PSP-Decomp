/* GT PSP EBOOT 0x003aa2b0 - Vec3 cross product; original evaluates z, x, y in that order. */
#include "r7_light.h"

void light_vec3_cross_003aa2b0(float *out, float *a, float *b)
{
    float a0, a1, a2;
    float b0, b1, b2;

    b0 = b[0];
    a0 = a[0];
    a1 = a[1];
    b2 = b[2];
    a2 = a[2];
    b1 = b[1];

    out[2] = (b1 * a0) - (a1 * b0);
    out[0] = (a1 * b2) - (a2 * b1);
    out[1] = (a2 * b0) - (b2 * a0);
}

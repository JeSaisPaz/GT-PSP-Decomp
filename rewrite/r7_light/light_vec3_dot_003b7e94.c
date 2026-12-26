/* GT PSP EBOOT 0x003b7e94 - Vec3 dot product, left-associative: (a0*b0 + a1*b1) + a2*b2. */
#include "r7_light.h"

float light_vec3_dot_003b7e94(float *a, float *b)
{
    return ((a[0] * b[0]) + (a[1] * b[1])) + (a[2] * b[2]);
}

/* GT PSP EBOOT 0x003b7f50 - componentwise Vec4 multiply: out = a * b. */
#include "r7_light.h"

void light_vec4_mul_003b7f50(float *out, float *a, float *b)
{
    out[0] = a[0] * b[0];
    out[1] = a[1] * b[1];
    out[2] = a[2] * b[2];
    out[3] = a[3] * b[3];
}

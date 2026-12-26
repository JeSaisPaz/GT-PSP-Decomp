/* GT PSP EBOOT 0x003a8428 - componentwise Vec3 subtract: out = a - b. */
#include "r7_light.h"

void light_vec3_sub_003a8428(float *out, float *a, float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

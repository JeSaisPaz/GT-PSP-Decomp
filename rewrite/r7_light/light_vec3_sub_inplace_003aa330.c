/* GT PSP EBOOT 0x003aa330 - in-place Vec3 subtract: out -= b. */
#include "r7_light.h"

void light_vec3_sub_inplace_003aa330(float *out, float *b)
{
    out[0] = out[0] - b[0];
    out[1] = out[1] - b[1];
    out[2] = out[2] - b[2];
}

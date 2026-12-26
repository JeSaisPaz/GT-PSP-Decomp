/* GT PSP EBOOT 0x003aa364 - Vec3 negate: out = -src. */
#include "r7_light.h"

void light_vec3_negate_003aa364(float *out, float *src)
{
    out[0] = -src[0];
    out[1] = -src[1];
    out[2] = -src[2];
}

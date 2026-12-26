/* GT PSP EBOOT 0x003b7ecc - Vec3 scale by the float stored at scalar_ptr: out = s * vec. */
#include "r7_light.h"

void light_vec3_scale_003b7ecc(float *out, float *vec, float *scalar_ptr)
{
    float scale = *scalar_ptr;

    out[0] = scale * vec[0];
    out[1] = scale * vec[1];
    out[2] = scale * vec[2];
}

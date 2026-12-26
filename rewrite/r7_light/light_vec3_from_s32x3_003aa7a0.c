/* GT PSP EBOOT 0x003aa7a0 - convert three s32 components to float Vec3. */
#include "r7_light.h"

void light_vec3_from_s32x3_003aa7a0(float *out, s32 *i0, s32 *i1, s32 *i2)
{
    out[0] = (float)*i0;
    out[1] = (float)*i1;
    out[2] = (float)*i2;
}

/* GT PSP EBOOT 0x003a13cc - copy the three-word Vec3 at source +0x30 into dst. */
#include "r7_light.h"

void light_copy_vec3_at_30_003a13cc(u32 *dst, R7LightVec3Source *src)
{
    dst[0] = src->vec_30[0];
    dst[1] = src->vec_30[1];
    dst[2] = src->vec_30[2];
}

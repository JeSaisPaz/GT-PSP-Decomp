/* GT PSP EBOOT 0x0044205c - true when any of the three floats is nonzero */
#include "r8_hot_batch_184.h"

u32 r8_hb184_any_vec3_nonzero_0044205c(const R8Vec3f *v)
{
    if (v->x != 0.0f || v->y != 0.0f || v->z != 0.0f)
        return 1u;
    return 0u;
}

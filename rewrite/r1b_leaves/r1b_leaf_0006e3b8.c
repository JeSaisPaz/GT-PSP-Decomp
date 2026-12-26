/* GT PSP EBOOT 0x0006e3b8 - copy vec3 into block at holder +0x5c */
#include "r1b_leaves.h"

R1bVec3 *r1b_scene_vec_copy_5c_0006e3b8(R1bVecHolder5c *self, const R1bVec3 *source)
{
    R1bVecBlock18 *block = GT_LOAD_P(R1bVecBlock18, self->block);
    float x = source->x;
    float y = source->y;
    float z = source->z;
    R1bVec3 *out = &block->vec;
    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}

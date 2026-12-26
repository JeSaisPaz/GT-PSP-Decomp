/* GT PSP EBOOT 0x00078b18 - copy vec3 into block at holder +4, field +0x3ec */
#include "r1b_leaves.h"

R1bVec3 *r1b_scene_vec_copy_3ec_00078b18(R1bSceneBlockRef *self, const R1bVec3 *source)
{
    R1bVecBlock3ec *block = GT_LOAD_P(R1bVecBlock3ec, self->block);
    float x = source->x;
    float y = source->y;
    float z = source->z;
    R1bVec3 *out = &block->vec;
    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}

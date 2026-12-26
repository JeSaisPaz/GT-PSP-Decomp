/* GT PSP EBOOT 0x00324de4 - move a vector's first component toward a target. */
#include "r6_scene.h"

R6SceneVec3F *r6_scene_vec_step_toward(float target, float factor, R6SceneVec3F *vec)
{
    vec->field_00 = vec->field_00 + (target - vec->field_08) * factor;
    return vec;
}

/* GT PSP EBOOT 0x00324f50 - damped vector step clearing x and updating y/z. */
#include "r6_scene.h"

R6SceneVec3F *r6_scene_vec_damped_step(float k, float damp, R6SceneVec3F *vec)
{
    float kd = k * damp;
    float y = vec->field_04 + vec->field_00 * k;

    vec->field_00 = 0.0f;
    y = y - y * kd;
    vec->field_04 = y;
    vec->field_08 = vec->field_08 + k * y;
    return vec;
}

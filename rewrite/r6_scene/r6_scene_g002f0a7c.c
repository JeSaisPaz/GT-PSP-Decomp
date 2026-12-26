/* GT PSP EBOOT 0x002f0a7c - r6_scene_g002f0a7c */
#include "r6_scene.h"

typedef struct R6SceneF002f0a7c_p_a0 {
    u8 pad_000[20];
    float field_14;
    u8 pad_018[12];
    float field_24;
} R6SceneF002f0a7c_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002f0a7c_p_a0, field_14) == 20, "r6scenef002f0a7c_p_a0 field_14");
_Static_assert(__builtin_offsetof(R6SceneF002f0a7c_p_a0, field_24) == 36, "r6scenef002f0a7c_p_a0 field_24");
_Static_assert(sizeof(R6SceneF002f0a7c_p_a0) >= 40, "r6scenef002f0a7c_p_a0 size");

extern float r6_scene_ext_002f09b4(const void *a0);

float r6_scene_g002f0a7c(R6SceneF002f0a7c_p_a0 * p_a0);

float r6_scene_g002f0a7c(R6SceneF002f0a7c_p_a0 * p_a0)
{
    float f_1;
    float f_2;
    f_2 = p_a0->field_24;
    f_1 = (float)r6_scene_ext_002f09b4(p_a0);
    return (((f_2 + 1.0f) * f_1) / p_a0->field_14);
}

/* GT PSP EBOOT 0x002f7d10 - r6_scene_g002f7d10 */
#include "r6_scene.h"

typedef struct R6SceneF002f7d10_p_a0 {
    u8 pad_000[16];
    u8 field_10;
    u8 pad_011[63];
    u8 field_50;
} R6SceneF002f7d10_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002f7d10_p_a0, field_10) == 16, "r6scenef002f7d10_p_a0 field_10");
_Static_assert(__builtin_offsetof(R6SceneF002f7d10_p_a0, field_50) == 80, "r6scenef002f7d10_p_a0 field_50");
_Static_assert(sizeof(R6SceneF002f7d10_p_a0) >= 81, "r6scenef002f7d10_p_a0 size");

extern void r6_scene_ext_003528dc(const void *a0);

void r6_scene_g002f7d10(R6SceneF002f7d10_p_a0 * p_a0);

void r6_scene_g002f7d10(R6SceneF002f7d10_p_a0 * p_a0)
{
    r6_scene_ext_003528dc(&p_a0->field_10);
    p_a0->field_50 = 0;
    return;
}

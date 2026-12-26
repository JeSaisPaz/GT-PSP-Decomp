/* GT PSP EBOOT 0x0030cc24 - r6_scene_g0030cc24 */
#include "r6_scene.h"

typedef struct R6SceneF0030cc24_p_a0 {
    u8 pad_000[20];
    u8 field_14;
} R6SceneF0030cc24_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF0030cc24_p_a0, field_14) == 20, "r6scenef0030cc24_p_a0 field_14");
_Static_assert(sizeof(R6SceneF0030cc24_p_a0) >= 21, "r6scenef0030cc24_p_a0 size");

extern void r6_scene_ext_0030ca7c(const void *a0, u32 a1);
extern void r6_scene_ext_00330888(const void *a0);
extern u32 r6_scene_ext_00330b24(const void *a0);

u32 r6_scene_g0030cc24(R6SceneF0030cc24_p_a0 * p_a0, u32 p_a1);

u32 r6_scene_g0030cc24(R6SceneF0030cc24_p_a0 * p_a0, u32 p_a1)
{
    r6_scene_ext_00330888(&p_a0->field_14);
    r6_scene_ext_0030ca7c(p_a0, p_a1);
    return r6_scene_ext_00330b24(&p_a0->field_14);
}

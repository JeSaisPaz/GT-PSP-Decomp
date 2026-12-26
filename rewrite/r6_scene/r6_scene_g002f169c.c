/* GT PSP EBOOT 0x002f169c - r6_scene_g002f169c */
#include "r6_scene.h"

typedef struct R6SceneF002f169c_p_a0 {
    u8 pad_000[156];
    s32 field_9c;
} R6SceneF002f169c_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002f169c_p_a0, field_9c) == 156, "r6scenef002f169c_p_a0 field_9c");
_Static_assert(sizeof(R6SceneF002f169c_p_a0) >= 160, "r6scenef002f169c_p_a0 size");

extern s32 r6_scene_ext_002f1668(const void *a0, u32 a1, u32 a2, u32 a3);

s32 r6_scene_g002f169c(R6SceneF002f169c_p_a0 * p_a0, u32 p_a1, u32 p_a2, u32 p_a3);

s32 r6_scene_g002f169c(R6SceneF002f169c_p_a0 * p_a0, u32 p_a1, u32 p_a2, u32 p_a3)
{
    s32 i_1;
    s32 i_2;
    i_1 = r6_scene_ext_002f1668(p_a0, p_a1, p_a2, p_a3);
    i_2 = 0;
    if ((-1 < i_1)) {
        i_2 = (p_a0->field_9c + (i_1 * 128));
    }
    return i_2;
}

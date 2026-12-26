/* GT PSP EBOOT 0x002f5500 - r6_scene_g002f5500 */
#include "r6_scene.h"

typedef struct R6SceneF002f5500_p_a0 {
    u8 pad_000[48];
    s32 field_30;
} R6SceneF002f5500_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002f5500_p_a0, field_30) == 48, "r6scenef002f5500_p_a0 field_30");
_Static_assert(sizeof(R6SceneF002f5500_p_a0) >= 52, "r6scenef002f5500_p_a0 size");

extern s32 r6_scene_ext_002f54cc(const void *a0, u32 a1, u32 a2, u32 a3);

s32 r6_scene_g002f5500(R6SceneF002f5500_p_a0 * p_a0, u32 p_a1, u32 p_a2, u32 p_a3);

s32 r6_scene_g002f5500(R6SceneF002f5500_p_a0 * p_a0, u32 p_a1, u32 p_a2, u32 p_a3)
{
    s32 i_1;
    s32 i_2;
    i_1 = r6_scene_ext_002f54cc(p_a0, p_a1, p_a2, p_a3);
    i_2 = 0;
    if ((-1 < i_1)) {
        i_2 = (p_a0->field_30 + (i_1 * 48));
    }
    return i_2;
}

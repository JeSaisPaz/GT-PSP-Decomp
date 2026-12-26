/* GT PSP EBOOT 0x002d290c - r6_scene_g002d290c */
#include "r6_scene.h"

typedef struct R6SceneF002d290c_p_a0 {
    u8 pad_000[32];
    s32 field_20;
} R6SceneF002d290c_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002d290c_p_a0, field_20) == 32, "r6scenef002d290c_p_a0 field_20");
_Static_assert(sizeof(R6SceneF002d290c_p_a0) >= 36, "r6scenef002d290c_p_a0 size");

extern u32 r6_scene_ext_003276f4(const void *a0);
extern void r6_scene_ext_00331254(u32 a0);
extern void r6_scene_ext_00360654(u32 a0);
extern void r6_scene_ext_0043a128(const void *a0);

void r6_scene_g002d290c(R6SceneF002d290c_p_a0 * p_a0);

void r6_scene_g002d290c(R6SceneF002d290c_p_a0 * p_a0)
{
    u32 u_1;
    u_1 = r6_scene_ext_003276f4(p_a0);
    r6_scene_ext_00331254(u_1);
    if ((p_a0->field_20 != 0)) {
        r6_scene_ext_00360654(p_a0->field_20);
    }
    r6_scene_ext_0043a128(p_a0);
    return;
}

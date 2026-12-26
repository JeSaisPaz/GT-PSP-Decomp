/* GT PSP EBOOT 0x002d2334 - r6_scene_g002d2334 */
#include "r6_scene.h"

typedef struct R6SceneF002d2334_p_a0 {
    u8 pad_000[28];
    u8 field_1c;
} R6SceneF002d2334_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002d2334_p_a0, field_1c) == 28, "r6scenef002d2334_p_a0 field_1c");
_Static_assert(sizeof(R6SceneF002d2334_p_a0) >= 29, "r6scenef002d2334_p_a0 size");

extern s32 r6_scene_ext_00326934(const void *a0, u32 a1, u32 a2);
extern void r6_scene_ext_00327800(const void *a0, const void *a1);
extern u32 r6_scene_ext_0043a24c(const void *a0, const void *a1);

void r6_scene_g002d2334(R6SceneF002d2334_p_a0 * p_a0, void * p_a1);

void r6_scene_g002d2334(R6SceneF002d2334_p_a0 * p_a0, void * p_a1)
{
    u32 u_1;
    if ((p_a1 == 0)) {
        return;
    }
    u_1 = r6_scene_ext_0043a24c(p_a0, p_a1);
    r6_scene_ext_00326934(&p_a0->field_1c, u_1, 0);
    r6_scene_ext_00327800(p_a0, p_a1);
    return;
}

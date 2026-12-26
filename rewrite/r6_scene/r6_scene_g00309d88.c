/* GT PSP EBOOT 0x00309d88 - r6_scene_g00309d88 */
#include "r6_scene.h"

typedef struct R6SceneF00309d88_p_a0 {
    u8 pad_000[4];
    u8 field_4;
    u8 pad_005[227];
    u8 field_e8;
} R6SceneF00309d88_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF00309d88_p_a0, field_4) == 4, "r6scenef00309d88_p_a0 field_4");
_Static_assert(__builtin_offsetof(R6SceneF00309d88_p_a0, field_e8) == 232, "r6scenef00309d88_p_a0 field_e8");
_Static_assert(sizeof(R6SceneF00309d88_p_a0) >= 233, "r6scenef00309d88_p_a0 size");

extern void r6_scene_ext_00330888(const void *a0);
extern u32 r6_scene_ext_00330b24(const void *a0);

u32 r6_scene_g00309d88(R6SceneF00309d88_p_a0 * p_a0);

u32 r6_scene_g00309d88(R6SceneF00309d88_p_a0 * p_a0)
{
    u8 b_1;
    r6_scene_ext_00330888(&p_a0->field_4);
    b_1 = p_a0->field_e8;
    p_a0->field_e8 = 1;
    r6_scene_ext_00330b24(&p_a0->field_4);
    return (u8) ((b_1 ^ 1));
}

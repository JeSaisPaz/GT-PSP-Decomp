/* GT PSP EBOOT 0x00307120 - r6_scene_g00307120 */
#include "r6_scene.h"

typedef struct R6SceneF00307120_p_a0 {
    u8 pad_000[8];
    u8 field_8;
    u8 pad_009[3];
    u32 field_c;
    u32 field_10;
} R6SceneF00307120_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF00307120_p_a0, field_8) == 8, "r6scenef00307120_p_a0 field_8");
_Static_assert(__builtin_offsetof(R6SceneF00307120_p_a0, field_c) == 12, "r6scenef00307120_p_a0 field_c");
_Static_assert(__builtin_offsetof(R6SceneF00307120_p_a0, field_10) == 16, "r6scenef00307120_p_a0 field_10");
_Static_assert(sizeof(R6SceneF00307120_p_a0) >= 20, "r6scenef00307120_p_a0 size");

extern void r6_scene_ext_00331254(u32 a0);

void r6_scene_g00307120(R6SceneF00307120_p_a0 * p_a0);

void r6_scene_g00307120(R6SceneF00307120_p_a0 * p_a0)
{
    p_a0->field_8 = 0;
    r6_scene_ext_00331254(p_a0->field_c);
    p_a0->field_10 = 0;
    p_a0->field_c = 0;
    return;
}

/* GT PSP EBOOT 0x002f3320 - r6_scene_g002f3320 */
#include "r6_scene.h"

typedef struct R6SceneF002f3320_p_a0 {
    u8 pad_000[8];
    u8 field_8;
    u8 pad_009[19];
    u32 field_1c;
} R6SceneF002f3320_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002f3320_p_a0, field_8) == 8, "r6scenef002f3320_p_a0 field_8");
_Static_assert(__builtin_offsetof(R6SceneF002f3320_p_a0, field_1c) == 28, "r6scenef002f3320_p_a0 field_1c");
_Static_assert(sizeof(R6SceneF002f3320_p_a0) >= 32, "r6scenef002f3320_p_a0 size");

extern void r6_scene_ext_00355adc(u32 a0);

void r6_scene_g002f3320(R6SceneF002f3320_p_a0 * p_a0);

void r6_scene_g002f3320(R6SceneF002f3320_p_a0 * p_a0)
{
    u8 b_1;
    b_1 = p_a0->field_8;
    if (((b_1 & 32) == 0)) {
        if (((s8)b_1 < '\0')) {
            r6_scene_ext_00355adc(p_a0->field_1c);
            b_1 = p_a0->field_8;
        }
        p_a0->field_8 = (b_1 & 127);
    }
    return;
}

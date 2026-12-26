/* GT PSP EBOOT 0x0030c3ec - r6_scene_g0030c3ec */
#include "r6_scene.h"

typedef struct R6SceneF0030c3ec_p_a0 {
    u8 pad_000[144];
    s32 field_90;
} R6SceneF0030c3ec_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF0030c3ec_p_a0, field_90) == 144, "r6scenef0030c3ec_p_a0 field_90");
_Static_assert(sizeof(R6SceneF0030c3ec_p_a0) >= 148, "r6scenef0030c3ec_p_a0 size");

extern void r6_scene_ext_0032a28c(u32 a0);

void r6_scene_g0030c3ec(R6SceneF0030c3ec_p_a0 * p_a0);

void r6_scene_g0030c3ec(R6SceneF0030c3ec_p_a0 * p_a0)
{
    if ((p_a0->field_90 != 0)) {
        r6_scene_ext_0032a28c(p_a0->field_90);
        p_a0->field_90 = 0;
    }
    return;
}

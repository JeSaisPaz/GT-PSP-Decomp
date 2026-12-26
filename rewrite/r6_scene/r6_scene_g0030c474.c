/* GT PSP EBOOT 0x0030c474 - r6_scene_g0030c474 */
#include "r6_scene.h"

typedef struct R6SceneF0030c474_p_a0 {
    u8 pad_000[100];
    u8 field_64;
    u8 pad_065[43];
    u32 field_90;
    u8 pad_094[8];
    u8 field_9c;
} R6SceneF0030c474_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF0030c474_p_a0, field_64) == 100, "r6scenef0030c474_p_a0 field_64");
_Static_assert(__builtin_offsetof(R6SceneF0030c474_p_a0, field_90) == 144, "r6scenef0030c474_p_a0 field_90");
_Static_assert(__builtin_offsetof(R6SceneF0030c474_p_a0, field_9c) == 156, "r6scenef0030c474_p_a0 field_9c");
_Static_assert(sizeof(R6SceneF0030c474_p_a0) >= 157, "r6scenef0030c474_p_a0 size");

extern void r6_scene_ext_0030c3ec(const void *a0);
extern void r6_scene_ext_00324c74(const void *a0);
extern void r6_scene_ext_0032a224(u32 a0);

void r6_scene_g0030c474(R6SceneF0030c474_p_a0 * p_a0);

void r6_scene_g0030c474(R6SceneF0030c474_p_a0 * p_a0)
{
    p_a0->field_9c = 1;
    r6_scene_ext_00324c74(&p_a0->field_64);
    r6_scene_ext_0032a224(p_a0->field_90);
    r6_scene_ext_0030c3ec(p_a0);
    return;
}

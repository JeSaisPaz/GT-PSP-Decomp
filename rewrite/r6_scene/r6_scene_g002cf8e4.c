/* GT PSP EBOOT 0x002cf8e4 - r6_scene_g002cf8e4 */
#include "r6_scene.h"

typedef struct R6SceneF002cf8e4_p_a0 {
    u8 pad_000[16];
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
    u8 pad_028[8];
    u32 field_30;
    u32 field_34;
    u32 field_38;
} R6SceneF002cf8e4_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002cf8e4_p_a0, field_10) == 16, "r6scenef002cf8e4_p_a0 field_10");
_Static_assert(__builtin_offsetof(R6SceneF002cf8e4_p_a0, field_14) == 20, "r6scenef002cf8e4_p_a0 field_14");
_Static_assert(__builtin_offsetof(R6SceneF002cf8e4_p_a0, field_18) == 24, "r6scenef002cf8e4_p_a0 field_18");
_Static_assert(__builtin_offsetof(R6SceneF002cf8e4_p_a0, field_1c) == 28, "r6scenef002cf8e4_p_a0 field_1c");
_Static_assert(__builtin_offsetof(R6SceneF002cf8e4_p_a0, field_20) == 32, "r6scenef002cf8e4_p_a0 field_20");
_Static_assert(__builtin_offsetof(R6SceneF002cf8e4_p_a0, field_24) == 36, "r6scenef002cf8e4_p_a0 field_24");
_Static_assert(__builtin_offsetof(R6SceneF002cf8e4_p_a0, field_30) == 48, "r6scenef002cf8e4_p_a0 field_30");
_Static_assert(__builtin_offsetof(R6SceneF002cf8e4_p_a0, field_34) == 52, "r6scenef002cf8e4_p_a0 field_34");
_Static_assert(__builtin_offsetof(R6SceneF002cf8e4_p_a0, field_38) == 56, "r6scenef002cf8e4_p_a0 field_38");
_Static_assert(sizeof(R6SceneF002cf8e4_p_a0) >= 60, "r6scenef002cf8e4_p_a0 size");

extern void r6_scene_ext_0031bd24(const void *a0, const void *a1);

void r6_scene_g002cf8e4(R6SceneF002cf8e4_p_a0 * p_a0);

void r6_scene_g002cf8e4(R6SceneF002cf8e4_p_a0 * p_a0)
{
    r6_scene_ext_0031bd24(p_a0, p_a0);
    p_a0->field_10 = 0;
    p_a0->field_14 = 0;
    p_a0->field_18 = 0;
    p_a0->field_1c = 0;
    p_a0->field_20 = 0;
    p_a0->field_24 = 0;
    p_a0->field_30 = 0;
    p_a0->field_38 = 0;
    p_a0->field_34 = 0;
    return;
}

/* GT PSP EBOOT 0x0030cb38 - r6_scene_g0030cb38 */
#include "r6_scene.h"

typedef struct R6SceneF0030cb38_p_a0 {
    u8 pad_000[20];
    u8 field_14;
    u8 pad_015[55];
    u8 field_4c;
} R6SceneF0030cb38_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF0030cb38_p_a0, field_14) == 20, "r6scenef0030cb38_p_a0 field_14");
_Static_assert(__builtin_offsetof(R6SceneF0030cb38_p_a0, field_4c) == 76, "r6scenef0030cb38_p_a0 field_4c");
_Static_assert(sizeof(R6SceneF0030cb38_p_a0) >= 77, "r6scenef0030cb38_p_a0 size");
typedef struct R6SceneF0030cb38_p_a1 {
    u8 pad_000[4];
    u8 field_4;
    u8 pad_005[55];
    u8 field_3c;
    u8 pad_03d[103];
    u32 field_a4;
} R6SceneF0030cb38_p_a1;
_Static_assert(__builtin_offsetof(R6SceneF0030cb38_p_a1, field_4) == 4, "r6scenef0030cb38_p_a1 field_4");
_Static_assert(__builtin_offsetof(R6SceneF0030cb38_p_a1, field_3c) == 60, "r6scenef0030cb38_p_a1 field_3c");
_Static_assert(__builtin_offsetof(R6SceneF0030cb38_p_a1, field_a4) == 164, "r6scenef0030cb38_p_a1 field_a4");
_Static_assert(sizeof(R6SceneF0030cb38_p_a1) >= 168, "r6scenef0030cb38_p_a1 size");

extern void r6_scene_ext_0030ca7c(const void *a0, const void *a1);
extern u8 r6_scene_ext_0031bcd4(const void *a0, const void *a1);
extern void r6_scene_ext_00330888(const void *a0);
extern u32 r6_scene_ext_00330b24(const void *a0);

void r6_scene_g0030cb38(R6SceneF0030cb38_p_a0 * p_a0, R6SceneF0030cb38_p_a1 * p_a1);

void r6_scene_g0030cb38(R6SceneF0030cb38_p_a0 * p_a0, R6SceneF0030cb38_p_a1 * p_a1)
{
    r6_scene_ext_00330888(&p_a0->field_14);
    r6_scene_ext_00330888(&p_a1->field_4);
    r6_scene_ext_0031bcd4(&p_a0->field_4c, &p_a1->field_3c);
    p_a1->field_a4 = 0;
    r6_scene_ext_00330b24(&p_a1->field_4);
    r6_scene_ext_0030ca7c(p_a0, p_a1);
    r6_scene_ext_00330b24(&p_a0->field_14);
    return;
}

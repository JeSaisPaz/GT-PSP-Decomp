/* GT PSP EBOOT 0x0030cbb4 - r6_scene_g0030cbb4 */
#include "r6_scene.h"

typedef struct R6SceneF0030cbb4_p_a0 {
    u8 pad_000[20];
    u8 field_14;
    u8 pad_015[43];
    u8 field_40;
} R6SceneF0030cbb4_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF0030cbb4_p_a0, field_14) == 20, "r6scenef0030cbb4_p_a0 field_14");
_Static_assert(__builtin_offsetof(R6SceneF0030cbb4_p_a0, field_40) == 64, "r6scenef0030cbb4_p_a0 field_40");
_Static_assert(sizeof(R6SceneF0030cbb4_p_a0) >= 65, "r6scenef0030cbb4_p_a0 size");
typedef struct R6SceneF0030cbb4_p_a1 {
    u8 pad_000[4];
    u8 field_4;
    u8 pad_005[55];
    u8 field_3c;
    u8 pad_03d[103];
    u32 field_a4;
} R6SceneF0030cbb4_p_a1;
_Static_assert(__builtin_offsetof(R6SceneF0030cbb4_p_a1, field_4) == 4, "r6scenef0030cbb4_p_a1 field_4");
_Static_assert(__builtin_offsetof(R6SceneF0030cbb4_p_a1, field_3c) == 60, "r6scenef0030cbb4_p_a1 field_3c");
_Static_assert(__builtin_offsetof(R6SceneF0030cbb4_p_a1, field_a4) == 164, "r6scenef0030cbb4_p_a1 field_a4");
_Static_assert(sizeof(R6SceneF0030cbb4_p_a1) >= 168, "r6scenef0030cbb4_p_a1 size");

extern void r6_scene_ext_0031bbec(const void *a0, const void *a1);
extern void r6_scene_ext_00330888(const void *a0);
extern u32 r6_scene_ext_00330b24(const void *a0);

u32 r6_scene_g0030cbb4(R6SceneF0030cbb4_p_a0 * p_a0, R6SceneF0030cbb4_p_a1 * p_a1);

u32 r6_scene_g0030cbb4(R6SceneF0030cbb4_p_a0 * p_a0, R6SceneF0030cbb4_p_a1 * p_a1)
{
    r6_scene_ext_00330888(&p_a0->field_14);
    r6_scene_ext_00330888(&p_a1->field_4);
    p_a1->field_a4 = 0;
    r6_scene_ext_0031bbec(&p_a0->field_40, &p_a1->field_3c);
    r6_scene_ext_00330b24(&p_a1->field_4);
    return r6_scene_ext_00330b24(&p_a0->field_14);
}

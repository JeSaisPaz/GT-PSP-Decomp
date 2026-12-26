/* GT PSP EBOOT 0x0030cf7c - r6_scene_g0030cf7c */
#include "r6_scene.h"

typedef struct R6SceneF0030cf7c_p_a0 {
    u8 pad_000[4];
    u8 field_4;
} R6SceneF0030cf7c_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF0030cf7c_p_a0, field_4) == 4, "r6scenef0030cf7c_p_a0 field_4");
_Static_assert(sizeof(R6SceneF0030cf7c_p_a0) >= 5, "r6scenef0030cf7c_p_a0 size");

extern u32 r6_scene_xdata_0054345c;
extern u32 r6_scene_xdata_00543468;
extern u8 r6_scene_xdata_00543494;
extern u8 r6_scene_ext_0031bcd4(u32 a0, const void *a1);
extern void r6_scene_ext_00330888(u32 a0);
extern u32 r6_scene_ext_00330b24(u32 a0);

void r6_scene_g0030cf7c(R6SceneF0030cf7c_p_a0 * p_a0);

void r6_scene_g0030cf7c(R6SceneF0030cf7c_p_a0 * p_a0)
{
    if ((r6_scene_xdata_00543494 == '\0')) {
        return;
    }
    r6_scene_ext_00330888(gt_u32_from_ptr(&r6_scene_xdata_00543468));
    r6_scene_ext_0031bcd4(gt_u32_from_ptr(&r6_scene_xdata_0054345c), &p_a0->field_4);
    r6_scene_ext_00330b24(gt_u32_from_ptr(&r6_scene_xdata_00543468));
    return;
}

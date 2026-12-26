/* GT PSP EBOOT 0x00305360 - r6_scene_g00305360 */
#include "r6_scene.h"

typedef struct R6SceneF00305360_p_a0 {
    u8 pad_000[285];
    u8 field_11d;
} R6SceneF00305360_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF00305360_p_a0, field_11d) == 285, "r6scenef00305360_p_a0 field_11d");
_Static_assert(sizeof(R6SceneF00305360_p_a0) >= 286, "r6scenef00305360_p_a0 size");

extern u32 r6_scene_xdata_00565170;
extern u8 r6_scene_ext_0032dab4(void * a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);

void r6_scene_g00305360(R6SceneF00305360_p_a0 * p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

void r6_scene_g00305360(R6SceneF00305360_p_a0 * p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    s32 i_1;
    i_1 = r6_scene_ext_0032dab4(gt_ptr_from_u32(gt_u32_from_ptr(&r6_scene_xdata_00565170)), p_a1, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    p_a0->field_11d = (i_1 != 0);
    return;
}

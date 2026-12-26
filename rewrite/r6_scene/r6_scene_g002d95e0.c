/* GT PSP EBOOT 0x002d95e0 - r6_scene_g002d95e0 */
#include "r6_scene.h"

typedef struct R6SceneF002d95e0_p_a0 {
    u8 pad_000[112];
    s32 field_70;
} R6SceneF002d95e0_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002d95e0_p_a0, field_70) == 112, "r6scenef002d95e0_p_a0 field_70");
_Static_assert(sizeof(R6SceneF002d95e0_p_a0) >= 116, "r6scenef002d95e0_p_a0 size");

extern u32 r6_scene_xdata_0053c668;
extern u32 r6_scene_xdata_0053c66c;
extern u32 r6_scene_xdata_0053c670;
extern void r6_scene_ext_002d941c(const void *a0);
extern void r6_scene_ext_002d9504(void);
extern void r6_scene_ext_002dab40(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);

void r6_scene_g002d95e0(R6SceneF002d95e0_p_a0 * p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

void r6_scene_g002d95e0(R6SceneF002d95e0_p_a0 * p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    if ((p_a0->field_70 != 0)) {
        r6_scene_ext_002d9504();
        r6_scene_xdata_0053c670 = (r6_scene_xdata_0053c670 + 1);
    }
    if ((0 < ((s32) r6_scene_xdata_0053c670))) {
        r6_scene_ext_002d941c(p_a0);
    }
    if (((0 < ((s32) r6_scene_xdata_0053c668)) || (0 < ((s32) r6_scene_xdata_0053c66c)))) {
        r6_scene_ext_002dab40(0x1u, p_a1, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    }
    return;
}

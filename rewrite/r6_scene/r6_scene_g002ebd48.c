/* GT PSP EBOOT 0x002ebd48 - r6_scene_g002ebd48 */
#include "r6_scene.h"

typedef struct R6SceneF002ebd48_p_a0 {
    u8 pad_000[60];
    s32 field_3c;
} R6SceneF002ebd48_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002ebd48_p_a0, field_3c) == 60, "r6scenef002ebd48_p_a0 field_3c");
_Static_assert(sizeof(R6SceneF002ebd48_p_a0) >= 64, "r6scenef002ebd48_p_a0 size");

extern void r6_scene_ext_002e7808(const void *a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);
extern void r6_scene_ext_002e782c(const void *a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);

void r6_scene_g002ebd48(R6SceneF002ebd48_p_a0 * p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

void r6_scene_g002ebd48(R6SceneF002ebd48_p_a0 * p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    s32 i_1;
    r6_scene_ext_002e7808(p_a0, p_a1, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    i_1 = 0;
    if ((0 < (p_a0->field_3c + -1))) {
        i_1 = (p_a0->field_3c + -1);
    }
    p_a0->field_3c = i_1;
    r6_scene_ext_002e782c(p_a0, p_a1, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    return;
}

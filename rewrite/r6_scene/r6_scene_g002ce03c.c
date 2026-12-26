/* GT PSP EBOOT 0x002ce03c - r6_scene_g002ce03c */
#include "r6_scene.h"

typedef struct R6SceneF002ce03c_p_a0 {
    u8 pad_000[668];
    u32 field_29c;
} R6SceneF002ce03c_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002ce03c_p_a0, field_29c) == 668, "r6scenef002ce03c_p_a0 field_29c");
_Static_assert(sizeof(R6SceneF002ce03c_p_a0) >= 672, "r6scenef002ce03c_p_a0 size");
typedef struct R6SceneF002ce03c_p_a1 {
    u8 pad_000[28];
    s32 field_1c;
} R6SceneF002ce03c_p_a1;
_Static_assert(__builtin_offsetof(R6SceneF002ce03c_p_a1, field_1c) == 28, "r6scenef002ce03c_p_a1 field_1c");
_Static_assert(sizeof(R6SceneF002ce03c_p_a1) >= 32, "r6scenef002ce03c_p_a1 size");

extern void r6_scene_ext_002d2398(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);

void r6_scene_g002ce03c(R6SceneF002ce03c_p_a0 * p_a0, R6SceneF002ce03c_p_a1 * p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

void r6_scene_g002ce03c(R6SceneF002ce03c_p_a0 * p_a0, R6SceneF002ce03c_p_a1 * p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    s32 i_1;
    i_1 = p_a1->field_1c;
    if ((i_1 == 0)) {
        return;
    }
    p_a1->field_1c = 0;
    r6_scene_ext_002d2398(p_a0->field_29c, i_1, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    return;
}

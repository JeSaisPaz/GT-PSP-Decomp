/* GT PSP EBOOT 0x002d27e0 - r6_scene_g002d27e0 */
#include "r6_scene.h"

typedef struct R6SceneF002d27e0_p_a0 {
    u8 pad_000[28];
    u8 field_1c;
} R6SceneF002d27e0_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002d27e0_p_a0, field_1c) == 28, "r6scenef002d27e0_p_a0 field_1c");
_Static_assert(sizeof(R6SceneF002d27e0_p_a0) >= 29, "r6scenef002d27e0_p_a0 size");

extern void r6_scene_ext_00326e10(const void *a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);
extern s32 r6_scene_ext_003275e0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);
extern u32 r6_scene_ext_00327760(const void *a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);
extern void r6_scene_ext_0043a138(const void *a0);

u32 r6_scene_g002d27e0(R6SceneF002d27e0_p_a0 * p_a0, s32 p_a1, s32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

u32 r6_scene_g002d27e0(R6SceneF002d27e0_p_a0 * p_a0, s32 p_a1, s32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    u32 u_1;
    s32 i_2;
    u32 u_3;
    u_1 = ((p_a1 + 3U) & 0xfffffffcu);
    i_2 = (p_a2 * u_1);
    r6_scene_ext_0043a138(p_a0);
    r6_scene_ext_00326e10(&p_a0->field_1c, p_a2, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    u_3 = r6_scene_ext_003275e0(i_2, p_a2, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    return r6_scene_ext_00327760(p_a0, u_3, i_2, (p_a1 + 0x3u), p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
}

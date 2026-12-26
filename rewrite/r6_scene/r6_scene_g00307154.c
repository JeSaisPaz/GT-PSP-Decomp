/* GT PSP EBOOT 0x00307154 - r6_scene_g00307154 */
#include "r6_scene.h"

typedef struct R6SceneF00307154_p_a0 {
    u8 pad_000[8];
    u8 field_8;
    u8 pad_009[3];
    u32 field_c;
    u32 field_10;
} R6SceneF00307154_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF00307154_p_a0, field_8) == 8, "r6scenef00307154_p_a0 field_8");
_Static_assert(__builtin_offsetof(R6SceneF00307154_p_a0, field_c) == 12, "r6scenef00307154_p_a0 field_c");
_Static_assert(__builtin_offsetof(R6SceneF00307154_p_a0, field_10) == 16, "r6scenef00307154_p_a0 field_10");
_Static_assert(sizeof(R6SceneF00307154_p_a0) >= 20, "r6scenef00307154_p_a0 size");

extern s32 r6_scene_ext_003274d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);
extern void * r6_scene_ext_00375a88(u32 a0, const void *a1, u32 a2);

void r6_scene_g00307154(R6SceneF00307154_p_a0 * p_a0, void * p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

void r6_scene_g00307154(R6SceneF00307154_p_a0 * p_a0, void * p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    u32 u_1;
    u_1 = r6_scene_ext_003274d8(0x10u, p_a2, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    p_a0->field_c = u_1;
    r6_scene_ext_00375a88(u_1, p_a1, p_a2);
    p_a0->field_8 = 1;
    p_a0->field_10 = p_a2;
    return;
}

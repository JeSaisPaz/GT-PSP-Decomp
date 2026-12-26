/* GT PSP EBOOT 0x002f4bb4 - r6_scene_g002f4bb4 */
#include "r6_scene.h"

typedef struct R6SceneF002f4bb4_p_a0 {
    u8 pad_000[148];
    u32 field_94;
    u8 pad_098[16];
    s32 field_a8;
} R6SceneF002f4bb4_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002f4bb4_p_a0, field_94) == 148, "r6scenef002f4bb4_p_a0 field_94");
_Static_assert(__builtin_offsetof(R6SceneF002f4bb4_p_a0, field_a8) == 168, "r6scenef002f4bb4_p_a0 field_a8");
_Static_assert(sizeof(R6SceneF002f4bb4_p_a0) >= 172, "r6scenef002f4bb4_p_a0 size");

extern void r6_scene_ext_002f4500(const void *a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);
extern void r6_scene_ext_0034f7cc(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);

void r6_scene_g002f4bb4(R6SceneF002f4bb4_p_a0 * p_a0, s32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

void r6_scene_g002f4bb4(R6SceneF002f4bb4_p_a0 * p_a0, s32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    (void)p_a2;
    (void)p_a3;
    (void)p_t0;
    (void)p_f12;
    if ((p_a0->field_a8 == 0)) {
        r6_scene_ext_002f4500(p_a0, p_a1, 0, 0, 0, p_t1, p_t2, p_t3, 0.0f, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
        return;
    }
    r6_scene_ext_0034f7cc(p_a0->field_94, (p_a0->field_a8 + (p_a1 << 0x5u)), 0, 0, 0, p_t1, p_t2, p_t3, 0.0f, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    return;
}

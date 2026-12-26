/* GT PSP EBOOT 0x002d1940 - r6_scene_g002d1940 */
#include "r6_scene.h"

typedef struct R6SceneF002d1940_p_a0 {
    u8 pad_000[72];
    u8 field_48;
    u8 pad_049[195];
    s8 field_10c;
} R6SceneF002d1940_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002d1940_p_a0, field_48) == 72, "r6scenef002d1940_p_a0 field_48");
_Static_assert(__builtin_offsetof(R6SceneF002d1940_p_a0, field_10c) == 268, "r6scenef002d1940_p_a0 field_10c");
_Static_assert(sizeof(R6SceneF002d1940_p_a0) >= 269, "r6scenef002d1940_p_a0 size");

extern u32 r6_scene_xdata_0053c598;
extern void r6_scene_ext_002d4294(const void *a0, const void *a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);
extern void r6_scene_ext_0031ba64(u32 a0, const void *a1);

void r6_scene_g002d1940(R6SceneF002d1940_p_a0 * p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

void r6_scene_g002d1940(R6SceneF002d1940_p_a0 * p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    (void)p_a1;
    if ((((u8) p_a0->field_10c) == '\0')) {
        return;
    }
    p_a0->field_10c = 0;
    r6_scene_ext_0031ba64(gt_u32_from_ptr(&r6_scene_xdata_0053c598), &p_a0->field_48);
    r6_scene_ext_002d4294(p_a0, &p_a0->field_48, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    return;
}

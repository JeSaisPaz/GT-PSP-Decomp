/* GT PSP EBOOT 0x002da52c - r6_scene_g002da52c */
#include "r6_scene.h"

typedef struct R6SceneF002da52c_p_a0 {
    u8 pad_000[232];
    s8 field_e8;
    u8 pad_0e9[1];
    s16 field_ea;
    u8 pad_0ec[16];
    float field_fc;
} R6SceneF002da52c_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002da52c_p_a0, field_e8) == 232, "r6scenef002da52c_p_a0 field_e8");
_Static_assert(__builtin_offsetof(R6SceneF002da52c_p_a0, field_ea) == 234, "r6scenef002da52c_p_a0 field_ea");
_Static_assert(__builtin_offsetof(R6SceneF002da52c_p_a0, field_fc) == 252, "r6scenef002da52c_p_a0 field_fc");
_Static_assert(sizeof(R6SceneF002da52c_p_a0) >= 256, "r6scenef002da52c_p_a0 size");

extern u32 r6_scene_ext_002dc968(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);

u32 r6_scene_g002da52c(R6SceneF002da52c_p_a0 * p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

u32 r6_scene_g002da52c(R6SceneF002da52c_p_a0 * p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    u32 u_1;
    u_1 = r6_scene_ext_002dc968(p_a0->field_ea, p_a1, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    if ((p_a0->field_e8 == '\0')) {
        if (((u_1 & 2) == 0)) {
            p_a0->field_e8 = 1;
            return 1;
        }
    } else {
        if (((u_1 & 2) != 0)) {
            p_a0->field_e8 = 0;
            p_a0->field_fc = (p_a0->field_fc + p_f12);
            return 1;
        }
    }
    return 0;
}

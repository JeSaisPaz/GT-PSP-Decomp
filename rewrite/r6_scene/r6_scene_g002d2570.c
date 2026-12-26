/* GT PSP EBOOT 0x002d2570 - r6_scene_g002d2570 */
#include "r6_scene.h"

typedef struct R6SceneF002d2570_p_a0 {
    u8 pad_000[34];
    u8 field_22;
    u8 pad_023[1];
    s16 field_24;
    u8 pad_026[2];
    s32 field_28;
    s32 field_2c;
} R6SceneF002d2570_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002d2570_p_a0, field_22) == 34, "r6scenef002d2570_p_a0 field_22");
_Static_assert(__builtin_offsetof(R6SceneF002d2570_p_a0, field_24) == 36, "r6scenef002d2570_p_a0 field_24");
_Static_assert(__builtin_offsetof(R6SceneF002d2570_p_a0, field_28) == 40, "r6scenef002d2570_p_a0 field_28");
_Static_assert(__builtin_offsetof(R6SceneF002d2570_p_a0, field_2c) == 44, "r6scenef002d2570_p_a0 field_2c");
_Static_assert(sizeof(R6SceneF002d2570_p_a0) >= 48, "r6scenef002d2570_p_a0 size");
typedef struct R6SceneF002d2570_p_a1 {
    s32 field_0;
    u32 field_4;
} R6SceneF002d2570_p_a1;
_Static_assert(__builtin_offsetof(R6SceneF002d2570_p_a1, field_0) == 0, "r6scenef002d2570_p_a1 field_0");
_Static_assert(__builtin_offsetof(R6SceneF002d2570_p_a1, field_4) == 4, "r6scenef002d2570_p_a1 field_4");
_Static_assert(sizeof(R6SceneF002d2570_p_a1) >= 8, "r6scenef002d2570_p_a1 size");

extern s32 r6_scene_ext_002b7e00(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);

u32 r6_scene_g002d2570(R6SceneF002d2570_p_a0 * p_a0, R6SceneF002d2570_p_a1 * p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

u32 r6_scene_g002d2570(R6SceneF002d2570_p_a0 * p_a0, R6SceneF002d2570_p_a1 * p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    s32 i_1;
    u32 u_2;
    u32 u_3;
    if ((p_a0->field_28 == 0)) {
        if ((p_a1->field_0 == 0)) {
            u_3 = 0;
        } else {
            i_1 = r6_scene_ext_002b7e00(p_a1->field_0, (p_a1->field_4 >> 0x1u), p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
            u_3 = 1;
            if ((i_1 == 0)) {
                u_3 = 0;
            } else {
                p_a0->field_28 = i_1;
                p_a0->field_2c = p_a1->field_0;
                u_2 = p_a1->field_4;
                p_a0->field_22 = 1;
                p_a0->field_24 = (s16)(u_2 >> 1);
            }
        }
    } else {
        u_3 = 0;
    }
    return u_3;
}

/* GT PSP EBOOT 0x002d5d5c - r6_scene_g002d5d5c */
#include "r6_scene.h"

typedef struct R6SceneF002d5d5c_p_a0 {
    u8 pad_000[8];
    s8 field_8;
    s8 field_9;
    u8 pad_00a[6];
    u32 field_10;
    u32 field_14;
    u8 pad_018[20];
    u32 field_2c;
} R6SceneF002d5d5c_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002d5d5c_p_a0, field_8) == 8, "r6scenef002d5d5c_p_a0 field_8");
_Static_assert(__builtin_offsetof(R6SceneF002d5d5c_p_a0, field_9) == 9, "r6scenef002d5d5c_p_a0 field_9");
_Static_assert(__builtin_offsetof(R6SceneF002d5d5c_p_a0, field_10) == 16, "r6scenef002d5d5c_p_a0 field_10");
_Static_assert(__builtin_offsetof(R6SceneF002d5d5c_p_a0, field_14) == 20, "r6scenef002d5d5c_p_a0 field_14");
_Static_assert(__builtin_offsetof(R6SceneF002d5d5c_p_a0, field_2c) == 44, "r6scenef002d5d5c_p_a0 field_2c");
_Static_assert(sizeof(R6SceneF002d5d5c_p_a0) >= 48, "r6scenef002d5d5c_p_a0 size");

extern s32 r6_scene_ext_002d5c18(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);

s32 r6_scene_g002d5d5c(R6SceneF002d5d5c_p_a0 * p_a0, s32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

s32 r6_scene_g002d5d5c(R6SceneF002d5d5c_p_a0 * p_a0, s32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    (void)p_a2;
    (void)p_a3;
    (void)p_t0;
    (void)p_t1;
    s8 c_1;
    s32 i_2;
    s32 i_3;
    s32 i_4;
    i_4 = -1;
    if (((p_a0->field_8 == 6) && (-1 < p_a1))) {
        c_1 = p_a0->field_9;
        i_2 = r6_scene_ext_002d5c18(p_a0->field_8, p_a0->field_9, p_a0->field_10, p_a0->field_14, 0, p_a0->field_2c, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
        i_3 = 256;
        if ((2 < c_1)) {
            i_3 = 637;
        }
        i_4 = (i_2 - i_3);
        if (((i_3 + p_a1) <= i_2)) {
            i_4 = p_a1;
        }
    }
    return i_4;
}

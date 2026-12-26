/* GT PSP EBOOT 0x0030203c - r6_scene_g0030203c */
#include "r6_scene.h"

typedef struct R6SceneF0030203c_p_a0 {
    u8 pad_000[12];
    u8 field_c;
} R6SceneF0030203c_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF0030203c_p_a0, field_c) == 12, "r6scenef0030203c_p_a0 field_c");
_Static_assert(sizeof(R6SceneF0030203c_p_a0) >= 13, "r6scenef0030203c_p_a0 size");
typedef struct R6SceneF0030203c_p_a1 {
    u8 pad_000[44];
    float field_2c;
    float field_30;
} R6SceneF0030203c_p_a1;
_Static_assert(__builtin_offsetof(R6SceneF0030203c_p_a1, field_2c) == 44, "r6scenef0030203c_p_a1 field_2c");
_Static_assert(__builtin_offsetof(R6SceneF0030203c_p_a1, field_30) == 48, "r6scenef0030203c_p_a1 field_30");
_Static_assert(sizeof(R6SceneF0030203c_p_a1) >= 52, "r6scenef0030203c_p_a1 size");
typedef struct R6SceneF0030203c_p_a2 {
    u8 pad_000[56];
    u8 field_38;
    u8 pad_039[23];
    u8 field_50;
} R6SceneF0030203c_p_a2;
_Static_assert(__builtin_offsetof(R6SceneF0030203c_p_a2, field_38) == 56, "r6scenef0030203c_p_a2 field_38");
_Static_assert(__builtin_offsetof(R6SceneF0030203c_p_a2, field_50) == 80, "r6scenef0030203c_p_a2 field_50");
_Static_assert(sizeof(R6SceneF0030203c_p_a2) >= 81, "r6scenef0030203c_p_a2 size");

extern float r6_scene_ext_003b7e94(const void *a0, const void *a1);

float r6_scene_g0030203c(R6SceneF0030203c_p_a0 * p_a0, R6SceneF0030203c_p_a1 * p_a1, R6SceneF0030203c_p_a2 * p_a2, float p_f12, float p_f13);

float r6_scene_g0030203c(R6SceneF0030203c_p_a0 * p_a0, R6SceneF0030203c_p_a1 * p_a1, R6SceneF0030203c_p_a2 * p_a2, float p_f12, float p_f13)
{
    float f_1;
    float f_2;
    float f_3;
    float f_4;
    f_2 = (float)r6_scene_ext_003b7e94(p_a0, &p_a2->field_38);
    f_3 = (float)r6_scene_ext_003b7e94(&p_a0->field_c, &p_a2->field_50);
    f_1 = p_a1->field_30;
    if ((p_f13 <= f_1)) {
        f_1 = p_f13;
    }
    f_4 = ((f_2 + f_3) * p_a1->field_2c);
    if (((-f_1 * p_f12) <= f_4)) {
        f_4 = (-f_1 * p_f12);
    }
    return f_4 + (f_2 + f_3);
}

/* GT PSP EBOOT 0x002dbcec - r6_scene_g002dbcec */
#include "r6_scene.h"

typedef struct R6SceneF002dbcec_p_a0 {
    u8 pad_000[12];
    u32 field_c;
    u8 pad_010[122];
    u8 field_8a;
    u8 field_8b;
} R6SceneF002dbcec_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002dbcec_p_a0, field_c) == 12, "r6scenef002dbcec_p_a0 field_c");
_Static_assert(__builtin_offsetof(R6SceneF002dbcec_p_a0, field_8a) == 138, "r6scenef002dbcec_p_a0 field_8a");
_Static_assert(__builtin_offsetof(R6SceneF002dbcec_p_a0, field_8b) == 139, "r6scenef002dbcec_p_a0 field_8b");
_Static_assert(sizeof(R6SceneF002dbcec_p_a0) >= 140, "r6scenef002dbcec_p_a0 size");

extern void r6_scene_ext_002e7808(const void *a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);
extern void r6_scene_ext_002e782c(const void *a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);

void r6_scene_g002dbcec(R6SceneF002dbcec_p_a0 * p_a0, s32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

void r6_scene_g002dbcec(R6SceneF002dbcec_p_a0 * p_a0, s32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    u32 u_1;
    u8 b_2;
    b_2 = 4;
    if ((p_a1 == 0)) {
        b_2 = 0;
    }
    if (((p_a0->field_8b & 4) != b_2)) {
        r6_scene_ext_002e7808(p_a0, p_a1, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
        p_a0->field_8a = (p_a0->field_8a | 4);
        p_a0->field_8b = ((p_a0->field_8b & 251) | b_2);
        r6_scene_ext_002e782c(p_a0, p_a1, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    }
    r6_scene_ext_002e7808(p_a0, p_a1, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    if ((p_a1 == 0)) {
        u_1 = (p_a0->field_c & 0xfffffffbu);
    } else {
        u_1 = (p_a0->field_c | 4);
    }
    p_a0->field_c = u_1;
    r6_scene_ext_002e782c(p_a0, p_a1, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    return;
}

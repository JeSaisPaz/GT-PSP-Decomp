/* GT PSP EBOOT 0x002d250c - r6_scene_g002d250c */
#include "r6_scene.h"

typedef struct R6SceneF002d250c_p_a1 {
    s32 field_0;
    s32 field_4;
} R6SceneF002d250c_p_a1;
_Static_assert(__builtin_offsetof(R6SceneF002d250c_p_a1, field_0) == 0, "r6scenef002d250c_p_a1 field_0");
_Static_assert(__builtin_offsetof(R6SceneF002d250c_p_a1, field_4) == 4, "r6scenef002d250c_p_a1 field_4");
_Static_assert(sizeof(R6SceneF002d250c_p_a1) >= 8, "r6scenef002d250c_p_a1 size");

extern s32 r6_scene_ext_002b79e8(const void *a0, const void *a1, const void *a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);

u32 r6_scene_g002d250c(u32 p_a0, R6SceneF002d250c_p_a1 * p_a1, void * p_a2, s32 p_a3, s32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

u32 r6_scene_g002d250c(u32 p_a0, R6SceneF002d250c_p_a1 * p_a1, void * p_a2, s32 p_a3, s32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    (void)p_a0;
    s32 i_1;
    p_a1->field_0 = 0;
    if ((p_a3 == 0)) {
        if ((p_t0 == 0)) {
            return 0;
        }
        i_1 = r6_scene_ext_002b79e8(p_a2, p_a1, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
        p_a1->field_0 = i_1;
        if ((i_1 != 0)) {
            p_a1->field_4 = p_t0;
            return 1;
        }
    }
    return 0;
}

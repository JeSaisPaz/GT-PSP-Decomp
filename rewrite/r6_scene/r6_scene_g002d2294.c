/* GT PSP EBOOT 0x002d2294 - r6_scene_g002d2294 */
#include "r6_scene.h"

typedef struct R6SceneF002d2294_p_a0 {
    u8 pad_000[29];
    s8 field_1d;
    u8 pad_01e[6];
    u32 field_24;
} R6SceneF002d2294_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002d2294_p_a0, field_1d) == 29, "r6scenef002d2294_p_a0 field_1d");
_Static_assert(__builtin_offsetof(R6SceneF002d2294_p_a0, field_24) == 36, "r6scenef002d2294_p_a0 field_24");
_Static_assert(sizeof(R6SceneF002d2294_p_a0) >= 40, "r6scenef002d2294_p_a0 size");

extern void r6_scene_ext_002b5cb0(const void *a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);
extern void r6_scene_ext_002b5cfc(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);
extern void r6_scene_ext_002b7678(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);

void r6_scene_g002d2294(R6SceneF002d2294_p_a0 * p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

void r6_scene_g002d2294(R6SceneF002d2294_p_a0 * p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    if ((p_a0->field_1d == '\0')) {
        return;
    }
    p_a0->field_1d = 0;
    r6_scene_ext_002b5cb0(p_a0, p_a1, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    r6_scene_ext_002b7678(p_a0->field_24, p_a1, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    r6_scene_ext_002b5cfc(p_a0->field_24, p_a1, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    return;
}

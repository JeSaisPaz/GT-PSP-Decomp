/* GT PSP EBOOT 0x003044a8 - r6_scene_g003044a8 */
#include "r6_scene.h"

typedef struct R6SceneF003044a8_p_a0 {
    u8 pad_000[4];
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u8 pad_02c[128];
    u8 field_ac;
} R6SceneF003044a8_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF003044a8_p_a0, field_4) == 4, "r6scenef003044a8_p_a0 field_4");
_Static_assert(__builtin_offsetof(R6SceneF003044a8_p_a0, field_8) == 8, "r6scenef003044a8_p_a0 field_8");
_Static_assert(__builtin_offsetof(R6SceneF003044a8_p_a0, field_c) == 12, "r6scenef003044a8_p_a0 field_c");
_Static_assert(__builtin_offsetof(R6SceneF003044a8_p_a0, field_10) == 16, "r6scenef003044a8_p_a0 field_10");
_Static_assert(__builtin_offsetof(R6SceneF003044a8_p_a0, field_14) == 20, "r6scenef003044a8_p_a0 field_14");
_Static_assert(__builtin_offsetof(R6SceneF003044a8_p_a0, field_18) == 24, "r6scenef003044a8_p_a0 field_18");
_Static_assert(__builtin_offsetof(R6SceneF003044a8_p_a0, field_1c) == 28, "r6scenef003044a8_p_a0 field_1c");
_Static_assert(__builtin_offsetof(R6SceneF003044a8_p_a0, field_20) == 32, "r6scenef003044a8_p_a0 field_20");
_Static_assert(__builtin_offsetof(R6SceneF003044a8_p_a0, field_24) == 36, "r6scenef003044a8_p_a0 field_24");
_Static_assert(__builtin_offsetof(R6SceneF003044a8_p_a0, field_28) == 40, "r6scenef003044a8_p_a0 field_28");
_Static_assert(__builtin_offsetof(R6SceneF003044a8_p_a0, field_ac) == 172, "r6scenef003044a8_p_a0 field_ac");
_Static_assert(sizeof(R6SceneF003044a8_p_a0) >= 173, "r6scenef003044a8_p_a0 size");

extern void r6_scene_ext_00304450(const void *a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);

u32 r6_scene_g003044a8(R6SceneF003044a8_p_a0 * p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

u32 r6_scene_g003044a8(R6SceneF003044a8_p_a0 * p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    p_a0->field_ac = 0;
    p_a0->field_4 = 0;
    p_a0->field_8 = 0;
    p_a0->field_c = 0;
    p_a0->field_10 = 0;
    p_a0->field_14 = 0;
    p_a0->field_18 = 0;
    p_a0->field_1c = 0;
    p_a0->field_20 = 0;
    p_a0->field_24 = 0;
    p_a0->field_28 = 0;
    r6_scene_ext_00304450(p_a0, p_a1, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    return 1;
}

/* GT PSP EBOOT 0x0030bb90 - r6_scene_g0030bb90 */
#include "r6_scene.h"

typedef struct R6SceneF0030bb90_p_a2 {
    u32 field_0;
    u32 field_4;
} R6SceneF0030bb90_p_a2;
_Static_assert(__builtin_offsetof(R6SceneF0030bb90_p_a2, field_0) == 0, "r6scenef0030bb90_p_a2 field_0");
_Static_assert(__builtin_offsetof(R6SceneF0030bb90_p_a2, field_4) == 4, "r6scenef0030bb90_p_a2 field_4");
_Static_assert(sizeof(R6SceneF0030bb90_p_a2) >= 8, "r6scenef0030bb90_p_a2 size");
typedef struct R6SceneFrameF0030bb90 {
    u32 l_20;
    u32 l_1c;
    u32 l_18;
    u32 l_14;
} R6SceneFrameF0030bb90;
_Static_assert(__builtin_offsetof(R6SceneFrameF0030bb90, l_20) == 0, "r6sceneframef0030bb90 l_20");
_Static_assert(__builtin_offsetof(R6SceneFrameF0030bb90, l_1c) == 4, "r6sceneframef0030bb90 l_1c");
_Static_assert(__builtin_offsetof(R6SceneFrameF0030bb90, l_18) == 8, "r6sceneframef0030bb90 l_18");
_Static_assert(__builtin_offsetof(R6SceneFrameF0030bb90, l_14) == 12, "r6sceneframef0030bb90 l_14");
_Static_assert(sizeof(R6SceneFrameF0030bb90) >= 16, "r6sceneframef0030bb90 size");

extern void *r6_scene_ext_0030b8f0(u32 a0, u32 a1, const void *a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);

void *r6_scene_g0030bb90(u32 p_a0, u32 p_a1, R6SceneF0030bb90_p_a2 * p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

void *r6_scene_g0030bb90(u32 p_a0, u32 p_a1, R6SceneF0030bb90_p_a2 * p_a2, u32 p_a3_word, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
  u8 p_a3 = (u8) p_a3_word;
    R6SceneFrameF0030bb90 frame;
    frame.l_14 = p_a2->field_4;
    frame.l_18 = p_a2->field_0;
    frame.l_20 = 0;
    frame.l_1c = 0;
    return r6_scene_ext_0030b8f0(p_a0, p_a1, &frame.l_20, (p_a3 & 0xffu), p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
}

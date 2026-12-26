/* GT PSP EBOOT 0x002e0a90 - r6_scene_g002e0a90 */
#include "r6_scene.h"

typedef struct R6SceneF002e0a90_p_a1 {
    u8 pad_000[24];
    s16 field_18;
} R6SceneF002e0a90_p_a1;
_Static_assert(__builtin_offsetof(R6SceneF002e0a90_p_a1, field_18) == 24, "r6scenef002e0a90_p_a1 field_18");
_Static_assert(sizeof(R6SceneF002e0a90_p_a1) >= 26, "r6scenef002e0a90_p_a1 size");
typedef struct R6SceneFrameF002e0a90 {
    u32 l_40;
    u32 l_3c;
    s32 l_38;
    u32 l_34;
    u32 l_30;
} R6SceneFrameF002e0a90;
_Static_assert(__builtin_offsetof(R6SceneFrameF002e0a90, l_40) == 0, "r6sceneframef002e0a90 l_40");
_Static_assert(__builtin_offsetof(R6SceneFrameF002e0a90, l_3c) == 4, "r6sceneframef002e0a90 l_3c");
_Static_assert(__builtin_offsetof(R6SceneFrameF002e0a90, l_38) == 8, "r6sceneframef002e0a90 l_38");
_Static_assert(__builtin_offsetof(R6SceneFrameF002e0a90, l_34) == 12, "r6sceneframef002e0a90 l_34");
_Static_assert(__builtin_offsetof(R6SceneFrameF002e0a90, l_30) == 16, "r6sceneframef002e0a90 l_30");
_Static_assert(sizeof(R6SceneFrameF002e0a90) >= 20, "r6sceneframef002e0a90 size");

extern void r6_scene_ext_002df828(u32 a0, const void *a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);
extern u32 r6_scene_ext_002e0a7c(u32 a0, const void *a1, u32 a2);

void r6_scene_g002e0a90(u32 p_a0, R6SceneF002e0a90_p_a1 * p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

void r6_scene_g002e0a90(u32 p_a0, R6SceneF002e0a90_p_a1 * p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    R6SceneFrameF002e0a90 frame;
    frame.l_3c = r6_scene_ext_002e0a7c(p_a0, p_a1, p_a2);
    frame.l_38 = (s32)p_a1->field_18;
    frame.l_40 = 0;
    frame.l_34 = p_a3;
    frame.l_30 = p_t0;
    r6_scene_ext_002df828(p_a0, &frame.l_40, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    return;
}

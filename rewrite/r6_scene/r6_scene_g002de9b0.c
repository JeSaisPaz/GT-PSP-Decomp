/* GT PSP EBOOT 0x002de9b0 - r6_scene_g002de9b0 */
#include "r6_scene.h"

typedef struct R6SceneF002de9b0_p_a0 {
    u8 pad_000[152];
    u32 field_98;
} R6SceneF002de9b0_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002de9b0_p_a0, field_98) == 152, "r6scenef002de9b0_p_a0 field_98");
_Static_assert(sizeof(R6SceneF002de9b0_p_a0) >= 156, "r6scenef002de9b0_p_a0 size");
typedef struct R6SceneFrameF002de9b0 {
    u32 l_50;
    u32 l_4c;
    u32 l_48;
    u8 frame_end[0x34];
} R6SceneFrameF002de9b0;
_Static_assert(__builtin_offsetof(R6SceneFrameF002de9b0, l_50) == 0, "r6sceneframef002de9b0 l_50");
_Static_assert(__builtin_offsetof(R6SceneFrameF002de9b0, l_4c) == 4, "r6sceneframef002de9b0 l_4c");
_Static_assert(__builtin_offsetof(R6SceneFrameF002de9b0, l_48) == 8, "r6sceneframef002de9b0 l_48");
_Static_assert(sizeof(R6SceneFrameF002de9b0) >= 12, "r6sceneframef002de9b0 size");

extern void r6_scene_ext_002e45e8(u32 a0, const void *a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);

void r6_scene_g002de9b0(R6SceneF002de9b0_p_a0 * p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

void r6_scene_g002de9b0(R6SceneF002de9b0_p_a0 * p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    R6SceneFrameF002de9b0 frame;
    frame.l_50 = 6;
    frame.l_4c = 0;
    frame.l_48 = p_a1;
    r6_scene_ext_002e45e8(p_a0->field_98, &frame.l_50, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    return;
}

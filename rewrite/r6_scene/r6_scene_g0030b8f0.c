/* GT PSP EBOOT 0x0030b8f0 - r6_scene_g0030b8f0 */
#include "r6_scene.h"

typedef struct R6SceneFrameF0030b8f0 {
    u32 l_20;
    u32 l_1c;
} R6SceneFrameF0030b8f0;
_Static_assert(__builtin_offsetof(R6SceneFrameF0030b8f0, l_20) == 0, "r6sceneframef0030b8f0 l_20");
_Static_assert(__builtin_offsetof(R6SceneFrameF0030b8f0, l_1c) == 4, "r6sceneframef0030b8f0 l_1c");
_Static_assert(sizeof(R6SceneFrameF0030b8f0) >= 8, "r6sceneframef0030b8f0 size");

extern s32 r6_scene_ext_0030b840(u32 a0, u32 a1, const void *a2, const void *a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);

void *r6_scene_g0030b8f0(u32 p_a0, u32 p_a1, void * p_a2, u8 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

void *r6_scene_g0030b8f0(u32 p_a0, u32 p_a1, void * p_a2, u8 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    R6SceneFrameF0030b8f0 frame;
    (void)p_t0;
    frame.l_20 = 0;
    frame.l_1c = 0;
    return gt_ptr_from_u32(r6_scene_ext_0030b840(p_a0, p_a1, &frame.l_20, p_a2, (p_a3 & 0xffu), p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19));
}

/* GT PSP EBOOT 0x00306340 - r6_scene_g00306340 */
#include "r6_scene.h"

typedef struct R6SceneFrameF00306340 {
    u32 l_30;
    u32 l_2c;
    u32 l_28;
    u32 l_24;
    u32 l_20;
    u32 l_1c;
    u32 l_18;
    u32 l_14;
} R6SceneFrameF00306340;
_Static_assert(__builtin_offsetof(R6SceneFrameF00306340, l_30) == 0, "r6sceneframef00306340 l_30");
_Static_assert(__builtin_offsetof(R6SceneFrameF00306340, l_2c) == 4, "r6sceneframef00306340 l_2c");
_Static_assert(__builtin_offsetof(R6SceneFrameF00306340, l_28) == 8, "r6sceneframef00306340 l_28");
_Static_assert(__builtin_offsetof(R6SceneFrameF00306340, l_24) == 12, "r6sceneframef00306340 l_24");
_Static_assert(__builtin_offsetof(R6SceneFrameF00306340, l_20) == 16, "r6sceneframef00306340 l_20");
_Static_assert(__builtin_offsetof(R6SceneFrameF00306340, l_1c) == 20, "r6sceneframef00306340 l_1c");
_Static_assert(__builtin_offsetof(R6SceneFrameF00306340, l_18) == 24, "r6sceneframef00306340 l_18");
_Static_assert(__builtin_offsetof(R6SceneFrameF00306340, l_14) == 28, "r6sceneframef00306340 l_14");
_Static_assert(sizeof(R6SceneFrameF00306340) >= 32, "r6sceneframef00306340 size");

extern u32 r6_scene_xdata_00543348;
extern void r6_scene_ext_00305538(const void *a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);
extern u32 r6_scene_ext_00305de4(const void *a0, u32 a1);

void r6_scene_g00306340(void * p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

void r6_scene_g00306340(void * p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    R6SceneFrameF00306340 frame;
    r6_scene_ext_00305de4(p_a0, p_a2);
    if ((r6_scene_xdata_00543348 != 0)) {
        frame.l_20 = 0xffffffffu;
        frame.l_30 = 5;
        frame.l_28 = 0;
        frame.l_24 = 0xffffffffu;
        frame.l_1c = 0;
        frame.l_18 = 0;
        frame.l_14 = 0;
        frame.l_2c = p_a1;
        r6_scene_ext_00305538(&frame.l_30, p_a2, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    }
    return;
}

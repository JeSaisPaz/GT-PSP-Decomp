/* GT PSP EBOOT 0x002ee3c0 - r6_scene_g002ee3c0 */
#include "r6_scene.h"

typedef struct R6SceneF002ee3c0_p_a0 {
    u8 pad_000[4];
    u32 field_4;
    u32 field_8;
} R6SceneF002ee3c0_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002ee3c0_p_a0, field_4) == 4, "r6scenef002ee3c0_p_a0 field_4");
_Static_assert(__builtin_offsetof(R6SceneF002ee3c0_p_a0, field_8) == 8, "r6scenef002ee3c0_p_a0 field_8");
_Static_assert(sizeof(R6SceneF002ee3c0_p_a0) >= 12, "r6scenef002ee3c0_p_a0 size");
typedef struct R6SceneFrameF002ee3c0 {
    u32 l_20;
    u32 l_1c;
    u32 l_18;
    u32 l_14;
} R6SceneFrameF002ee3c0;
_Static_assert(__builtin_offsetof(R6SceneFrameF002ee3c0, l_20) == 0, "r6sceneframef002ee3c0 l_20");
_Static_assert(__builtin_offsetof(R6SceneFrameF002ee3c0, l_1c) == 4, "r6sceneframef002ee3c0 l_1c");
_Static_assert(__builtin_offsetof(R6SceneFrameF002ee3c0, l_18) == 8, "r6sceneframef002ee3c0 l_18");
_Static_assert(__builtin_offsetof(R6SceneFrameF002ee3c0, l_14) == 12, "r6sceneframef002ee3c0 l_14");
_Static_assert(sizeof(R6SceneFrameF002ee3c0) >= 16, "r6sceneframef002ee3c0 size");

extern u32 r6_scene_ext_0043b490(const void *a0, const void *a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);

u32 r6_scene_g002ee3c0(R6SceneF002ee3c0_p_a0 * p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

u32 r6_scene_g002ee3c0(R6SceneF002ee3c0_p_a0 * p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    R6SceneFrameF002ee3c0 frame;
    (void)p_a2;
    frame.l_1c = p_a0->field_8;
    frame.l_18 = p_a0->field_4;
    frame.l_14 = 0;
    frame.l_20 = 0;
    return r6_scene_ext_0043b490(&frame.l_18, &frame.l_20, p_a1, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
}

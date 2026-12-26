/* GT PSP EBOOT 0x002e0afc - r6_scene_g002e0afc */
#include "r6_scene.h"

typedef struct R6SceneFrameF002e0afc {
    u32 l_30;
    u32 l_2c;
    u32 l_28;
    u8 frame_end[0x14];
} R6SceneFrameF002e0afc;
_Static_assert(__builtin_offsetof(R6SceneFrameF002e0afc, l_30) == 0, "r6sceneframef002e0afc l_30");
_Static_assert(__builtin_offsetof(R6SceneFrameF002e0afc, l_2c) == 4, "r6sceneframef002e0afc l_2c");
_Static_assert(__builtin_offsetof(R6SceneFrameF002e0afc, l_28) == 8, "r6sceneframef002e0afc l_28");
_Static_assert(sizeof(R6SceneFrameF002e0afc) >= 12, "r6sceneframef002e0afc size");

extern void r6_scene_ext_002df9c4(u32 a0, const void *a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);
extern u32 r6_scene_ext_002e0a7c(u32 a0, u32 a1, u32 a2);

void r6_scene_g002e0afc(u32 p_a0, u32 p_a1, u32 p_a2, s32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

void r6_scene_g002e0afc(u32 p_a0, u32 p_a1, u32 p_a2, s32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    R6SceneFrameF002e0afc frame;
    frame.l_2c = r6_scene_ext_002e0a7c(p_a0, p_a1, p_a2);
    if ((p_a3 == 0)) {
        frame.l_30 = 4;
    } else {
        frame.l_30 = 2;
    }
    frame.l_28 = (u32)(p_a3 != 0);
    r6_scene_ext_002df9c4(p_a0, &frame.l_30, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    return;
}

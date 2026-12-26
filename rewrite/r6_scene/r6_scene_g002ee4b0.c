/* GT PSP EBOOT 0x002ee4b0 - r6_scene_g002ee4b0 */
#include "r6_scene.h"

extern void r6_scene_ext_002ee3fc(u32 a0, const void *a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);
extern u8 r6_scene_ext_002eea98(const void *a0);
extern void r6_scene_ext_002f4490(u32 a0, const void *a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);
extern void r6_scene_ext_002f7ef4(u32 a0, const void *a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);

void r6_scene_g002ee4b0(u32 p_a0, void * p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

void r6_scene_g002ee4b0(u32 p_a0, void * p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    s32 i_1;
    i_1 = r6_scene_ext_002eea98(p_a1);
    if ((i_1 != 0)) {
        r6_scene_ext_002f7ef4(p_a0, p_a1, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    }
    r6_scene_ext_002ee3fc(p_a0, p_a1, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    r6_scene_ext_002f4490(p_a0, p_a1, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    return;
}

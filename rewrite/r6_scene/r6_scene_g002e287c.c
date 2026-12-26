/* GT PSP EBOOT 0x002e287c - r6_scene_g002e287c */
#include "r6_scene.h"

extern u32 r6_scene_xdata_0053c978;
extern u32 r6_scene_xdata_0053c99c;
extern u32 r6_scene_xdata_0053c9b4;
extern u32 r6_scene_xdata_0053c9cc;
extern void r6_scene_ext_002d45c8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);
extern void * r6_scene_ext_00332018(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);

void r6_scene_g002e287c(u32 p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

void r6_scene_g002e287c(u32 p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    (void)p_a0;
    if ((r6_scene_xdata_0053c978 != 0)) {
        r6_scene_ext_002d45c8(r6_scene_xdata_0053c99c, p_a1, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
        r6_scene_ext_002d45c8(r6_scene_xdata_0053c9b4, p_a1, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
        r6_scene_ext_002d45c8(r6_scene_xdata_0053c9cc, p_a1, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
        r6_scene_ext_00332018(gt_u32_from_ptr(&r6_scene_xdata_0053c978), 0, 0xc0u, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    }
    return;
}

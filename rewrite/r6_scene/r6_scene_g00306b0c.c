/* GT PSP EBOOT 0x00306b0c - r6_scene_g00306b0c */
#include "r6_scene.h"

extern u32 r6_scene_xdata_0054334c;
extern u32 r6_scene_ext_00306a7c(u32 a0, u32 a1);

u32 r6_scene_g00306b0c(u32 p_a0);

u32 r6_scene_g00306b0c(u32 p_a0)
{
    return r6_scene_ext_00306a7c(gt_u32_from_ptr(&r6_scene_xdata_0054334c), p_a0);
}

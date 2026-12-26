/* GT PSP EBOOT 0x0030576c - r6_scene_g0030576c */
#include "r6_scene.h"

extern u32 r6_scene_xdata_005433e8;
extern u8 r6_scene_ext_0033053c(u32 a0);

u32 r6_scene_g0030576c(u32 p_a0);

u32 r6_scene_g0030576c(u32 p_a0)
{
    (void)p_a0;
    u8 u_1;
    u_1 = r6_scene_ext_0033053c(gt_u32_from_ptr(&r6_scene_xdata_005433e8));
    return (u8) (u_1);
}

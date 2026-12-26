/* GT PSP EBOOT 0x00306bc0 - r6_scene_g00306bc0 */
#include "r6_scene.h"

extern u32 r6_scene_xdata_00543344;
extern u32 r6_scene_xdata_00543348;
extern u32 r6_scene_xdata_005433e8;
extern void r6_scene_ext_003304e0(u32 a0);
extern void r6_scene_ext_0033057c(u32 a0);

void r6_scene_g00306bc0(u32 p_a0, u32 p_a1, u32 p_a2);

void r6_scene_g00306bc0(u32 p_a0, u32 p_a1, u32 p_a2)
{
    (void)p_a0;
    r6_scene_ext_003304e0(gt_u32_from_ptr(&r6_scene_xdata_005433e8));
    r6_scene_xdata_00543344 = p_a2;
    r6_scene_xdata_00543348 = p_a1;
    r6_scene_ext_0033057c(gt_u32_from_ptr(&r6_scene_xdata_005433e8));
    return;
}

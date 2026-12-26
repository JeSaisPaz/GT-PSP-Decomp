/* GT PSP EBOOT 0x00306988 - r6_scene_g00306988 */
#include "r6_scene.h"

extern u32 r6_scene_xdata_0054334c;
extern u32 r6_scene_ext_00306910(u32 a0, u32 a1);

u32 r6_scene_g00306988(u32 p_a0);

u32 r6_scene_g00306988(u32 p_a0)
{
    return r6_scene_ext_00306910(gt_u32_from_ptr(&r6_scene_xdata_0054334c), p_a0);
}

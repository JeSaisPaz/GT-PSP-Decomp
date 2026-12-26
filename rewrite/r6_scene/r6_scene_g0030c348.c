/* GT PSP EBOOT 0x0030c348 - r6_scene_g0030c348 */
#include "r6_scene.h"

extern u32 r6_scene_xdata_00543498;
extern u32 r6_scene_xdata_0054349c;
extern void r6_scene_ext_0031799c(u32 a0);

u32 r6_scene_g0030c348(u32 p_a0);

u32 r6_scene_g0030c348(u32 p_a0)
{
    (void)p_a0;
    r6_scene_ext_0031799c(r6_scene_xdata_0054349c);
    r6_scene_xdata_0054349c = 0;
    return r6_scene_xdata_00543498;
}

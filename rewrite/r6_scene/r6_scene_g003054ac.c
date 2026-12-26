/* GT PSP EBOOT 0x003054ac - r6_scene_g003054ac */
#include "r6_scene.h"

extern u32 r6_scene_xdata_00543448;
extern u32 r6_scene_xdata_0054344c;
extern void r6_scene_ext_0031799c(u32 a0);
extern void r6_scene_ext_00331254(u32 a0);

void r6_scene_g003054ac(u32 p_a0);

void r6_scene_g003054ac(u32 p_a0)
{
    (void)p_a0;
    u8 b_1;
    s32 i_2;
    i_2 = r6_scene_xdata_0054344c;
    b_1 = (r6_scene_xdata_0054344c != 0);
    r6_scene_xdata_0054344c = 0;
    if (b_1) {
        r6_scene_ext_0031799c(i_2);
    }
    r6_scene_ext_00331254(r6_scene_xdata_00543448);
    r6_scene_xdata_00543448 = 0;
    return;
}

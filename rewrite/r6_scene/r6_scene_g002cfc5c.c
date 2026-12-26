/* GT PSP EBOOT 0x002cfc5c - r6_scene_g002cfc5c */
#include "r6_scene.h"

extern u32 r6_scene_xdata_0053c4cc;
extern u32 r6_scene_ext_002cf9e4(u32 a0, u32 a1);
extern s32 r6_scene_ext_002cfa14(u32 a0, u32 a1);

u32 r6_scene_g002cfc5c(u32 p_a0);

u32 r6_scene_g002cfc5c(u32 p_a0)
{
    s32 i_1;
    u32 u_2;
    i_1 = r6_scene_xdata_0053c4cc;
    if ((r6_scene_xdata_0053c4cc == 0)) {
        return 0;
    }
    u_2 = r6_scene_ext_002cfa14(r6_scene_xdata_0053c4cc, p_a0);
    u_2 = r6_scene_ext_002cf9e4(i_1, u_2);
    return u_2;
}

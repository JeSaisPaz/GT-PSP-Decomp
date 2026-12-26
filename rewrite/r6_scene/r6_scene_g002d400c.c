/* GT PSP EBOOT 0x002d400c - r6_scene_g002d400c */
#include "r6_scene.h"

extern void r6_scene_ext_002d3e28(u32 a0, u32 a1, u32 a2);
extern void r6_scene_ext_002d3eb0(u32 a0, u32 a1, u32 a2);

void r6_scene_g002d400c(u32 p_a0, u32 p_a1, u32 p_a2, u8 p_a3);

void r6_scene_g002d400c(u32 p_a0, u32 p_a1, u32 p_a2, u8 p_a3)
{
    (void)p_a3;
    r6_scene_ext_002d3e28(p_a0, p_a1, p_a2);
    r6_scene_ext_002d3eb0(p_a0, p_a1, p_a2);
    return;
}

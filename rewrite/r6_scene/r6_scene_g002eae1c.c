/* GT PSP EBOOT 0x002eae1c - r6_scene_g002eae1c */
#include "r6_scene.h"

extern void r6_scene_ext_002ead10(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6);

void r6_scene_g002eae1c(u32 p_a0, u32 p_a1, u32 p_a2, u32 p_a3);

void r6_scene_g002eae1c(u32 p_a0, u32 p_a1, u32 p_a2, u32 p_a3)
{
    r6_scene_ext_002ead10(p_a0, 0, p_a1, p_a2, p_a3, 0, 0);
    return;
}

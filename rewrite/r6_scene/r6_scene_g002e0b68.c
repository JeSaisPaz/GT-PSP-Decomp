/* GT PSP EBOOT 0x002e0b68 - r6_scene_g002e0b68 */
#include "r6_scene.h"

extern s32 r6_scene_ext_002df5bc(u32 a0, u32 a1);
extern u32 r6_scene_ext_002e0a7c(u32 a0, u32 a1, u32 a2);

u32 r6_scene_g002e0b68(u32 p_a0, u32 p_a1, u32 p_a2);

u32 r6_scene_g002e0b68(u32 p_a0, u32 p_a1, u32 p_a2)
{
    u32 u_1;
    s32 i_2;
    u_1 = r6_scene_ext_002e0a7c(p_a0, p_a1, p_a2);
    i_2 = r6_scene_ext_002df5bc(p_a0, u_1);
    u_1 = 3;
    if ((i_2 == 0)) {
        u_1 = 0;
    }
    return u_1;
}

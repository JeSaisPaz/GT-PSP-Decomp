/* GT PSP EBOOT 0x002eae50 - r6_scene_g002eae50 */
#include "r6_scene.h"

extern void r6_scene_ext_002ead10(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6);
extern void r6_scene_ext_002eaef4(u32 a0);
extern s32 r6_scene_ext_002eafd4(u32 a0, u32 a1);

s32 r6_scene_g002eae50(u32 p_a0, u32 p_a1, u32 p_a2);

s32 r6_scene_g002eae50(u32 p_a0, u32 p_a1, u32 p_a2)
{
    r6_scene_ext_002eaef4(p_a0);
    r6_scene_ext_002ead10(p_a0, 0x1u, p_a1, p_a2, 0, 0, 0);
    return r6_scene_ext_002eafd4(p_a0, 0x1u);
}

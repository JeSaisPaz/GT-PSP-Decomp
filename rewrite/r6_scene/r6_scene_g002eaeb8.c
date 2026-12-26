/* GT PSP EBOOT 0x002eaeb8 - r6_scene_g002eaeb8 */
#include "r6_scene.h"

extern s32 r6_scene_ext_002ead10(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6);

s32 r6_scene_g002eaeb8(u32 p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1);

s32 r6_scene_g002eaeb8(u32 p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1)
{
    return r6_scene_ext_002ead10(p_a0, 0x2u, p_a1, p_a2, p_a3, p_t0, p_t1);
}

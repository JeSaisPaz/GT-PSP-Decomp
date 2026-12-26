/* GT PSP EBOOT 0x002ebc14 - r6_scene_g002ebc14 */
#include "r6_scene.h"

extern u32 r6_scene_xdata_0053df70;
extern u32 r6_scene_xdata_0053df74;
extern u32 r6_scene_ext_003804d0(u32 a0, u32 a1);

void r6_scene_g002ebc14(u32 p_a0, s32 p_a1, s32 p_a2);

void r6_scene_g002ebc14(u32 p_a0, s32 p_a1, s32 p_a2)
{
    (void)p_a0;
    u8 b_1;
    b_1 = (p_a1 < 0);
    if ((128 < p_a1)) {
        p_a1 = 128;
    }
    if (b_1) {
        p_a1 = 0;
    }
    r6_scene_xdata_0053df70 = (p_a1 << 5);
    b_1 = (p_a2 < 0);
    if ((128 < p_a2)) {
        p_a2 = 128;
    }
    if (b_1) {
        p_a2 = 0;
    }
    r6_scene_xdata_0053df74 = (p_a2 << 5);
    r6_scene_ext_003804d0(r6_scene_xdata_0053df70, r6_scene_xdata_0053df74);
    return;
}

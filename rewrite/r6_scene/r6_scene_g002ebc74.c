/* GT PSP EBOOT 0x002ebc74 - r6_scene_g002ebc74 */
#include "r6_scene.h"

extern u32 r6_scene_xdata_0053df78;
extern u32 r6_scene_xdata_0053df7c;
extern u32 r6_scene_ext_003805e8(u32 a0, u32 a1);

void r6_scene_g002ebc74(u32 p_a0, s32 p_a1, s32 p_a2);

void r6_scene_g002ebc74(u32 p_a0, s32 p_a1, s32 p_a2)
{
    (void)p_a0;
    u8 b_1;
    if ((p_a1 == 0)) {
        b_1 = (p_a2 < 0);
        if ((127 < p_a2)) {
            p_a2 = 127;
        }
        if (b_1) {
            p_a2 = 0;
        }
        r6_scene_xdata_0053df78 = p_a2;
    } else {
        if ((p_a1 != 1)) {
            return;
        }
        b_1 = (p_a2 < 0);
        if ((127 < p_a2)) {
            p_a2 = 127;
        }
        if (b_1) {
            p_a2 = 0;
        }
        r6_scene_xdata_0053df7c = p_a2;
    }
    r6_scene_ext_003805e8(r6_scene_xdata_0053df78, r6_scene_xdata_0053df7c);
    return;
}

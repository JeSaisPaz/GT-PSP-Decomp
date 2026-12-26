/* GT PSP EBOOT 0x002cfb00 - r6_scene_g002cfb00 */
#include "r6_scene.h"

extern u32 r6_scene_xdata_0053c4cc;
extern u32 r6_scene_xdata_0053c4d0;
extern void r6_scene_ext_00331254(u32 a0);

void r6_scene_g002cfb00(u32 p_a0);

void r6_scene_g002cfb00(u32 p_a0)
{
    (void)p_a0;
    r6_scene_xdata_0053c4d0 = (r6_scene_xdata_0053c4d0 + -1);
    if ((r6_scene_xdata_0053c4d0 == 0)) {
        r6_scene_ext_00331254(r6_scene_xdata_0053c4cc);
        r6_scene_xdata_0053c4cc = 0;
    }
    return;
}

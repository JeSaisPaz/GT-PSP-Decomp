/* GT PSP EBOOT 0x002e7798 - r6_scene_g002e7798 */
#include "r6_scene.h"

extern u32 r6_scene_xdata_0053dadc;
extern u32 sceKernelSignalSema(u32 a0, u32 a1);

s32 r6_scene_g002e7798(u32 p_a0);

s32 r6_scene_g002e7798(u32 p_a0)
{
    (void)p_a0;
    return sceKernelSignalSema(r6_scene_xdata_0053dadc, 1);
}

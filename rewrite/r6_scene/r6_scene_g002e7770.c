/* GT PSP EBOOT 0x002e7770 - r6_scene_g002e7770: wait side of the 0x53dadc semaphore (0x2e7798 signals).
 * Not in Ghidra's function list; 0x2e6d38 stores its address as a callback. */
#include "r6_scene.h"

extern u32 r6_scene_xdata_0053dadc;
extern u32 sceKernelWaitSema(u32 a0, u32 a1, u32 a2);

s32 r6_scene_g002e7770(u32 p_a0);

s32 r6_scene_g002e7770(u32 p_a0)
{
    (void)p_a0;
    return sceKernelWaitSema(r6_scene_xdata_0053dadc, 1, 0);
}

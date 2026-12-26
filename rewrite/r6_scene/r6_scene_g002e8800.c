/* GT PSP EBOOT 0x002e8800 - r6_scene_g002e8800 */
#include "r6_scene.h"

typedef struct R6SceneF002e8800_p_a0 {
    u8 pad_000[48];
    s16 field_30;
    u8 pad_032[2];
    s8 field_34;
} R6SceneF002e8800_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002e8800_p_a0, field_30) == 48, "r6scenef002e8800_p_a0 field_30");
_Static_assert(__builtin_offsetof(R6SceneF002e8800_p_a0, field_34) == 52, "r6scenef002e8800_p_a0 field_34");
_Static_assert(sizeof(R6SceneF002e8800_p_a0) >= 53, "r6scenef002e8800_p_a0 size");

extern u32 r6_scene_xdata_0053df44;
extern u32 r6_scene_xdata_0053df58;
extern u32 r6_scene_xdata_0053df5c;
extern u32 sceAtracReleaseAtracID(u32 a0);
extern u32 sceKernelDelayThread(u32 a0);
extern u32 sceKernelSignalSema(u32 a0, u32 a1);
extern u32 sceKernelWaitSema(u32 a0, u32 a1, u32 a2);

void r6_scene_g002e8800(R6SceneF002e8800_p_a0 * p_a0);

void r6_scene_g002e8800(R6SceneF002e8800_p_a0 * p_a0)
{
    if ((-1 < p_a0->field_34)) {
        sceAtracReleaseAtracID((s32)p_a0->field_34);
        sceKernelDelayThread(10000);
        p_a0->field_34 = 255;
        sceKernelWaitSema(r6_scene_xdata_0053df44, 1, 0);
        if ((p_a0->field_30 == 4096)) {
            r6_scene_xdata_0053df5c = (r6_scene_xdata_0053df5c + -1);
        } else {
            if ((p_a0->field_30 == 4097)) {
                r6_scene_xdata_0053df58 = (r6_scene_xdata_0053df58 + -1);
            }
        }
        sceKernelSignalSema(r6_scene_xdata_0053df44, 1);
    }
    return;
}

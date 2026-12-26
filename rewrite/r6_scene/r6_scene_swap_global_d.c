/* GT PSP EBOOT 0x002d5784 - swap the word at 0x0053c5d8. */
#include "r6_scene.h"

u32 r6_scene_swap_global_d(u32 value)
{
    u32 old = r6_scene_global_0053c5d8;

    r6_scene_global_0053c5d8 = value;
    return old;
}

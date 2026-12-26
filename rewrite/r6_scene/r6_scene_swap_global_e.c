/* GT PSP EBOOT 0x002e801c - swap the word at 0x0053db68. */
#include "r6_scene.h"

u32 r6_scene_swap_global_e(u32 value)
{
    u32 old = r6_scene_global_0053db68;

    r6_scene_global_0053db68 = value;
    return old;
}

/* GT PSP EBOOT 0x0030e05c - round the count up to the next power-of-two class from 0x20 through 0x1000. */
#include "r6_scene.h"

u32 r6_scene_size_class_pow2(s32 count)
{
    if (count < 0x20)
        return 0x20;
    if (count < 0x40)
        return 0x40;
    if (count < 0x80)
        return 0x80;
    if (count < 0x100)
        return 0x100;
    if (count < 0x200)
        return 0x200;
    if (count < 0x400)
        return 0x400;
    if (count < 0x800)
        return 0x800;
    return 0x1000;
}

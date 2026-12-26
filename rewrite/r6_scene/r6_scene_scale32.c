/* GT PSP EBOOT 0x002dbc5c - scale a 32-bit value by 32. */
#include "r6_scene.h"

u32 r6_scene_scale32(u32 value)
{
    return value << 5;
}

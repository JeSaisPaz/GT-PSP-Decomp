/* GT PSP EBOOT 0x002e0ba4 - return first when non-zero, otherwise second. */
#include "r6_scene.h"

u32 r6_scene_pick_nonzero(u32 first, u32 second)
{
    return first ? first : second;
}

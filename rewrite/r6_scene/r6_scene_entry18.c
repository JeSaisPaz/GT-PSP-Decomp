/* GT PSP EBOOT 0x0033abd0 - return the 0x18-byte entry at index below 0x20. */
#include "r6_scene.h"

u32 r6_scene_entry18(u32 base, u32 index)
{
    if (index < 0x20u)
        return base + index * 0x18u;
    return 0;
}

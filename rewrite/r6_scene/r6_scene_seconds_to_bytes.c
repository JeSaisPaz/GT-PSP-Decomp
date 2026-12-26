/* GT PSP EBOOT 0x003176a8 - split seconds into hour/min/sec bytes. */
#include "r6_scene.h"

u32 r6_scene_seconds_to_bytes(s32 seconds)
{
    return (u32)((seconds / 3600) & 0xff) |
           ((u32)(((seconds % 3600) / 60) & 0xff) << 8) |
           ((u32)(((seconds % 3600) % 60) & 0xff) << 16);
}

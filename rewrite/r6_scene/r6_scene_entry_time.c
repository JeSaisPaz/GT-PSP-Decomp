/* GT PSP EBOOT 0x002eb9b0 - time value of an entry when its kind is 1. */
#include "r6_scene.h"

extern float r6_scene_fn_002eb958(u32 key);

float r6_scene_entry_time(u32 key);

float r6_scene_entry_time(u32 key)
{
    return r6_scene_fn_002eb958(key);
}

/* GT PSP EBOOT 0x002ddd50 - query the sync signal count of the sound object. */
#include "r6_scene.h"

extern u32 r6_scene_fn_002ddd20(u32 self);

u32 r6_scene_sync_signal_count(u32 self);

u32 r6_scene_sync_signal_count(u32 self)
{
    return r6_scene_fn_002ddd20(self);
}

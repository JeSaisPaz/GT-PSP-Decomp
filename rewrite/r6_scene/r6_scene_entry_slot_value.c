/* GT PSP EBOOT 0x002eba40 - scaled table value indexed by entry and slot. */
#include "r6_scene.h"

extern float r6_scene_fn_002eb9cc(u32 key, s32 slot);

float r6_scene_entry_slot_value(u32 key, s32 slot);

float r6_scene_entry_slot_value(u32 key, s32 slot)
{
    return r6_scene_fn_002eb9cc(key, slot);
}

/* GT PSP EBOOT 0x002f3c8c - write the 16-byte split descriptor and clear its selector. */
#include "r6_scene.h"

void r6_scene_split_set(s32 index, u32 p0, u32 p1, u32 p2, u32 p3)
{
    R6SceneSplitEntry *entry = r6_scene_split_005431c4 + index;

    entry->field_0c = p3;
    entry->field_00 = p0;
    entry->field_04 = p1;
    entry->field_08 = p2;
    r6_scene_global_005431c0 = 0;
}

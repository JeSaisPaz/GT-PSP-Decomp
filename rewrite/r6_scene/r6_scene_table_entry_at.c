/* GT PSP EBOOT 0x002f945c - base word plus 28-byte-strided slot offset. */
#include "r6_scene.h"

u32 r6_scene_table_entry_at(const R6SceneStrideTable *table, u32 value, u32 index)
{
    u32 slot = value + (u32)table->field_04 * index;

    return table->field_00 + slot * 0x1cu;
}

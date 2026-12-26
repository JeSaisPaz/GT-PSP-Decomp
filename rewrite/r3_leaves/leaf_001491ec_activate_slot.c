/* GT PSP EBOOT 0x001491EC - mark the selected record slot inactive and then active. */
#include "r3_leaves.h"

u32 leaf_001491ec_activate_slot(R3LeafArray4 *world, u32 index)
{
    R3RaceCarRecord *slot;

    if (!((s32)index < world->count))
        return 0u;
    slot = r3_fn_00148f40(world, index);
    slot->word_08 = 0u;
    slot = r3_fn_00148f40(world, index);
    slot->word_04 = 1u;
    return 1u;
}

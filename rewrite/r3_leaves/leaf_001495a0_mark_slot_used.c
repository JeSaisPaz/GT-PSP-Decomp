/* GT PSP EBOOT 0x001495A0 - mark the selected active record slot used. */
#include "r3_leaves.h"

u32 leaf_001495a0_mark_slot_used(R3LeafArray4 *world, u32 index)
{
    R3RaceCarRecord *slot;

    if (!((s32)index < world->count))
        return 0u;
    slot = r3_fn_00148f40(world, index);
    if (slot->word_04 == 0u)
        return 0u;
    slot->word_08 = 1u;
    return 1u;
}

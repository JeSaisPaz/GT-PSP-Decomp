/* GT PSP EBOOT 0x001495F0 - clear the used flag of the selected active record slot. */
#include "r3_batch.h"

u32 leaf_001495f0_clear_slot_used(R3LeafArray4 *world, u32 index)
{
    R3RaceCarRecord *slot;

    if (!((s32)index < world->count))
        return 0u;
    slot = r3_fn_00148f40(world, index);
    if (slot->word_04 == 0u)
        return 0u;
    slot->word_08 = 0u;
    return 1u;
}

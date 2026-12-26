/* GT PSP EBOOT 0x0014924C - clear and release a used race slot when its index is in range. */
#include "r3_leaves.h"

u32 leaf_0014924c_deactivate_slot(R3LeafArray4 *world, u32 index)
{
    R3RaceCarRecord *slot;

    if (!((s32)index < world->count))
        return 0u;
    slot = r3_fn_00148f40(world, index);
    if (slot->word_04 == 0u)
        return 0u;
    slot->word_08 = 0u;
    r3_fn_00154d48(world, index);
    r3_fn_00155ee4(world, index);
    return 1u;
}

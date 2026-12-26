/* GT PSP EBOOT 0x00148f40 - race-record entry at index in the array at holder+0x4. */
#include "r3_leaves.h"

R3RaceCarRecord *leaf_00148f40_array2100_entry(R3LeafArray4 *self, s32 index)
{
    return GT_LOAD_P(R3RaceCarRecord, self->array) + (u32)index;
}

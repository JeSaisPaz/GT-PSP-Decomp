/* GT PSP EBOOT 0x0013e68c - address of slot[table[row/2][column]] (slots of 0x268 at +0x4A8). */
#include "r3_leaves.h"

R3TyreSlot *leaf_0013e68c_slot_from_table(R3CarSpec *self, s32 row, s32 column)
{
    const u32 r = (u32)(row >> 1);
    const u32 slot = self->tyre_index[r][(u32)column];
    return &self->slots_4A8[slot];
}

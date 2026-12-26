/* GT PSP EBOOT 0x000d8128 - store an 8-byte entry (its first byte zeroed) in the owner's table */
#include "g3_missing.h"

void gen_g3_missing_000d8128(s32 index, const u8 *entry, const EntryOwner_000d8128 *owner)
{
    u8 *slot = GT_LOAD_P(u8, owner->entries_598) + index * 8;

    __builtin_memcpy(slot, entry, 8);
    slot[0] = 0;
}

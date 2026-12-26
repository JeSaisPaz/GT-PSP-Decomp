/* GT PSP EBOOT 0x000aebd0 - entry `index` of a 0x400-byte-stride array, or null when its bit in the
 * presence bitmap is clear */
#include "g3_missing.h"

void *gen_g3_missing_000aebd0(const Slots_000aebd0 *self, s32 index)
{
    const u32 *word = GT_LOAD_P(const u32, self->present_2f0);
    u32 bit = 0;
    if (index < 0) {
        word -= ((u32)~index >> 5) + 1;
    } else {
        word += (u32)index >> 5;
        bit = (u32)index & 31;
    }
    if ((*word & (1u << bit)) == 0)
        return 0;
    return GT_LOAD_P(u8, self->entries_2dc) + index * 0x400;
}

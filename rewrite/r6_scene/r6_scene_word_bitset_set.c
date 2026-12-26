/* GT PSP EBOOT 0x00326934 - set or clear a most-significant-first bit in a word array. */
#include "r6_scene.h"

R6SceneBitsetWords *r6_scene_word_bitset_set(R6SceneBitsetWords *self, u32 index, u8 on)
{
    u32 *word = &GT_LOAD_P(u32, self->words)[index >> 5];
    u32 mask = 1u << ((~index) & 31u);

    if ((u8)on != 0)
        *word |= mask;
    else
        *word &= ~mask;
    return self;
}

/* GT PSP EBOOT 0x00326908 - test a most-significant-first bit in a word array. */
#include "r6_scene.h"

u32 r6_scene_word_bitset_test(R6SceneBitsetWords *self, u32 index)
{
    u32 mask = 1u << ((~index) & 31u);

    return (GT_LOAD_P(u32, self->words)[index >> 5] & mask) != 0u;
}

/* GT PSP EBOOT 0x0043bbf0 - stores value in each of eight consecutive words */
#include "r8_hot_batch_173.h"

void r8_hb173_fill_eight_words_0043bbf0(R8EightWords *dst, u32 value)
{
    u32 i;
    for (i = 0; i < 8u; ++i)
        dst->word[i] = value;
}

/* GT PSP EBOOT 0x000830a4 - pair array element count at +8 */
#include "r1b_leaves.h"

u32 r1b_pair_range8_count_000830a4(R1bPairRangeAt8 *self)
{
    s32 bytes = (s32)((u8 *)GT_LOAD_P(R1bPair8, self->end) - (u8 *)GT_LOAD_P(R1bPair8, self->begin));
    return (u32)(bytes >> 3);
}

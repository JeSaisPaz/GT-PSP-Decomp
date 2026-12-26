/* GT PSP EBOOT 0x000844d4 - pair array element count at +0x0c */
#include "r1b_leaves.h"

u32 r1b_pair_rangec_count_000844d4(R1bPairRangeAtC *self)
{
    s32 bytes = (s32)((u8 *)GT_LOAD_P(R1bPair8, self->end) - (u8 *)GT_LOAD_P(R1bPair8, self->begin));
    return (u32)(bytes >> 3);
}

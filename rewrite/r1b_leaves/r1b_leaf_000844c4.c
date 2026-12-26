/* GT PSP EBOOT 0x000844c4 - pair array element at +0x0c */
#include "r1b_leaves.h"

R1bPair8 *r1b_pair_rangec_at_000844c4(R1bPairRangeAtC *self, u32 index)
{
    return &GT_LOAD_P(R1bPair8, self->begin)[index];
}

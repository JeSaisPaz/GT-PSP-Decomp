/* GT PSP EBOOT 0x00083094 - pair array element at +8 */
#include "r1b_leaves.h"

R1bPair8 *r1b_pair_range8_at_00083094(R1bPairRangeAt8 *self, u32 index)
{
    return &GT_LOAD_P(R1bPair8, self->begin)[index];
}

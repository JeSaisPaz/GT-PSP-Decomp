/* GT PSP EBOOT 0x0008b3cc - clear two-word pair */
#include "r1b_leaves.h"

void r1b_pair_clear_0008b3cc(R1bPair8 *self)
{
    self->first = 0;
    self->second = 0;
}

/* GT PSP EBOOT 0x00147F60 - prepare a temporary curve block, then evaluate the curve at x. */
#include "r3_leaves.h"

float leaf_00147f60_curve_pair(const R3CurveRecord *self, float x)
{
    u8 block[0x40];

    r3_fn_00154324(block);
    return r3_fn_001428c0(x, self);
}

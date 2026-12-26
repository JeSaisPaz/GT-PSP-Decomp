/* GT PSP EBOOT 0x00151774 - 1 when owner byte +2 is set or signed half at +0x74C is negative. */
#include "r3_leaves.h"

u32 leaf_00151774_owner_flag_or_low(R3CarHolder *self)
{
    const R3CarPhysics *q = GT_LOAD_P(R3CarPhysics, self->car);
    if (q->byte_02 == 0u && q->half_74C >= 0)
        return 0u;
    return 1u;
}

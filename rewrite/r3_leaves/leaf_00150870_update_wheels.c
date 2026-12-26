/* GT PSP EBOOT 0x00150870 - run the two wheel update passes. */
#include "r3_leaves.h"

void leaf_00150870_update_wheels(R3CarHolder *self)
{
    r3_fn_001507a0(self);
    r3_fn_0015069c(self);
}

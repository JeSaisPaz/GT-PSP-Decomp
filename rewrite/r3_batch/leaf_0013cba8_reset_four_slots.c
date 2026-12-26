/* GT PSP EBOOT 0x0013CBA8 - reset all four wheel slots through 0x13CA98. */
#include "r3_batch.h"

void leaf_0013cba8_reset_four_slots(R3CarHolder *self)
{
    u32 index;

    for (index = 0u; index != 4u; ++index)
        r3_fn_0013ca98(self, index);
}

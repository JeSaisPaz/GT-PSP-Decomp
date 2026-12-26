/* GT PSP EBOOT 0x001426A0 - initialize the cold-start rate block once and forward the scaling state. */
#include "r3_leaves.h"

void leaf_001426a0_cold_start_block(R3ColdStart *self, u32 a1, u32 a2, u32 a3)
{
    u32 value = a1 == 0xFFFFFFFFu ? 0u : a1;

    (void)a3;

    if ((a2 & 255u) == 0u && self->initialized_00 != 0u)
        return;
    r3_fn_001531e0(self->rates_29C);
    r3_fn_0015ba54(&self->block_04, value);
    self->initialized_00 = 1;
}

/* GT PSP EBOOT 0x00136814 - reset blend table bytes (+1..+3 = 4), optional counters, cap +0x21 at 50. */
#include "r3_leaves.h"

u32 leaf_00136814_blend_table_reset(R3EnvSettings *self, u32 reset)
{
    reset &= 0xFFu;
    self->channel_03 = 4u;
    self->channel_01 = 4u;
    self->channel_02 = 4u;
    if (reset != 0u) {
        self->counter_08 = 0u;
        self->counter_10 = 0u;
        self->counter_18 = 0u;
    }
    if (self->damper_21 >= 51u)
        self->damper_21 = 50u;
    return 50u;
}

/* GT PSP EBOOT 0x00173390 - clear slot bytes at base+0x14B/0x156/0x14A. */
#include "r3_leaves.h"

void leaf_00173390_slot_clear(R3UpdateContext *self, u32 index)
{
    self->flags_14A[(index << 1) + 1u] = 0u;
    self->counters_156[index] = 0u;
    self->flags_14A[index << 1] = 0u;
}

/* GT PSP EBOOT 0x00173558 - set halfword self + 2*index + 0x156 to 1, return 1. */
#include "r3_misc.h"

u32 misc_00173558_slot_set_one(R3UpdateContext *self, u32 index)
{
    self->counters_156[index] = 1u;
    return 1u;
}

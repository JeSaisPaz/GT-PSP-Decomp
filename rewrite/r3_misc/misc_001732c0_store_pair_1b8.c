/* GT PSP EBOOT 0x001732C0 - store f13 at +0x1C0, value at +0x1B8, f12 at +0x1BC. */
#include "r3_misc.h"

void misc_001732c0_store_pair_1b8(float x12, float x13, R3UpdateContext *self, u32 value)
{
    self->value_1C0 = x13;
    self->value_1B8 = value;
    self->value_1BC = x12;
}

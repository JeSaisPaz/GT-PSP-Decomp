/* GT PSP EBOOT 0x001732E0 - store f12..f15 at +0x1C8..+0x1D4. */
#include "r3_misc.h"

void misc_001732e0_store_quad_1c8(float x12, float x13, float x14, float x15, R3UpdateContext *self)
{
    self->value_1D4 = x15;
    self->value_1C8 = x12;
    self->value_1CC = x13;
    self->value_1D0 = x14;
}

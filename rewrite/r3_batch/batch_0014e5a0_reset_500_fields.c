/* GT PSP EBOOT 0x0014E5A0 - rotate halfwords of owner+0x500 and clear +0x50A/+0x50E/+0x50F. */
#include "r3_batch.h"

void batch_0014e5a0_reset_500_fields(R3CarHolder *self)
{
    R3CarPhysics *owner = GT_LOAD_P(R3CarPhysics, self->car);
    u16 value = owner->field_500;
    owner->byte_50F = 0u;
    owner->field_500 = 0u;
    owner->field_502 = value;
    owner->byte_50E = 0u;
    owner->byte_50A = 0u;
}

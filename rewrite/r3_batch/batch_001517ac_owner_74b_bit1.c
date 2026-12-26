/* GT PSP EBOOT 0x001517AC - bit 1 of owner byte +0x74B. */
#include "r3_batch.h"

u32 batch_001517ac_owner_74b_bit1(R3CarHolder *self)
{
    return (GT_LOAD_P(R3CarPhysics, self->car)->flags_74B >> 1) & 1u;
}

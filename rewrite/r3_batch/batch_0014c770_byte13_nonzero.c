/* GT PSP EBOOT 0x0014C770 - whether the byte at +0x13 is non-zero. */
#include "r3_batch.h"

u32 batch_0014c770_byte13_nonzero(R3GearProfile *self)
{
    return self->byte_13 != 0u ? 1u : 0u;
}

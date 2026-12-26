/* GT PSP EBOOT 0x00141630 - 1 when the allowed object's float at +0x20 is not 0.0. */
#include "r3_batch.h"

u32 batch_00141630_float_20_nonzero(const R3AllowedTarget *self)
{
    return self->value_20 == 0.0f ? 0u : 1u;
}

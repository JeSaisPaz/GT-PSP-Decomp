/* GT PSP EBOOT 0x00184f24 - store byte at +0x1ea */
#include "c1_core.h"

void core_leaves_00184f24(GtCoreU8_1ea *self, u32 value)
{
    self->value = (u8)value;
}

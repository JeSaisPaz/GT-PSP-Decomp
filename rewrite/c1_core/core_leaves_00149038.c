/* GT PSP EBOOT 0x00149038 - store byte at +0xc */
#include "c1_core.h"

void core_leaves_00149038(GtCoreU8_c *self, u32 value)
{
    self->value = (u8)value;
}

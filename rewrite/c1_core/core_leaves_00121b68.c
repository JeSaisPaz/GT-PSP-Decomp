/* GT PSP EBOOT 0x00121b68 - store word at +0xc */
#include "c1_core.h"

void core_leaves_00121b68(GtCoreU32_c *self, u32 value)
{
    self->value = value;
}

/* GT PSP EBOOT 0x000d6f70 - store word at +0x14c */
#include "c1_core.h"

void core_leaves_000d6f70(GtCoreU32_14c *self, u32 value)
{
    self->value = value;
}

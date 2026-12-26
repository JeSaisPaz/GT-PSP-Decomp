/* GT PSP EBOOT 0x000d6d00 - store word at +0x3c */
#include "c1_core.h"

void core_leaves_000d6d00(GtCoreU32_3c *self, u32 value)
{
    self->value = value;
}

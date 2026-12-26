/* GT PSP EBOOT 0x0009467c - store word at +0x3c */
#include "c1_core.h"

void core_leaves_0009467c(GtCoreU32_3c *self, u32 value)
{
    self->value = value;
}

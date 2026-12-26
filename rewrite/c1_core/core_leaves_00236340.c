/* GT PSP EBOOT 0x00236340 - store word at +0x1c */
#include "c1_core.h"

void core_leaves_00236340(GtCoreU32_1c *self, u32 value)
{
    self->value = value;
}

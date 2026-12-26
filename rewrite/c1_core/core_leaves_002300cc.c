/* GT PSP EBOOT 0x002300cc - store word at +0x1c */
#include "c1_core.h"

void core_leaves_002300cc(GtCoreU32_1c *self, u32 value)
{
    self->value = value;
}

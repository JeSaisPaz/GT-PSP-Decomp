/* GT PSP EBOOT 0x002be214 - store word field at +0x1c. */
#include "c2_leaves.h"

void c2_leaf_set_field_002be214(C2LeafU32_001c *self, u32 value)
{
    self->value = value;
}

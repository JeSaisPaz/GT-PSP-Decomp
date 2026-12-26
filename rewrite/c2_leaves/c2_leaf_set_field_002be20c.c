/* GT PSP EBOOT 0x002be20c - store word field at +0x18. */
#include "c2_leaves.h"

void c2_leaf_set_field_002be20c(C2LeafU32_0018 *self, u32 value)
{
    self->value = value;
}

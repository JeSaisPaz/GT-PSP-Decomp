/* GT PSP EBOOT 0x002be6a4 - store word field at +0x0. */
#include "c2_leaves.h"

void c2_leaf_set_field_002be6a4(C2LeafU32_0000 *self, u32 value)
{
    self->value = value;
}

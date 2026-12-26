/* GT PSP EBOOT 0x002be204 - store word field at +0x4. */
#include "c2_leaves.h"

void c2_leaf_set_field_002be204(C2LeafU32_0004 *self, u32 value)
{
    self->value = value;
}

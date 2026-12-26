/* GT PSP EBOOT 0x002815d8 - store word field at +0x14. */
#include "c2_leaves.h"

void c2_leaf_set_field_002815d8(C2LeafU32_0014 *self, u32 value)
{
    self->value = value;
}

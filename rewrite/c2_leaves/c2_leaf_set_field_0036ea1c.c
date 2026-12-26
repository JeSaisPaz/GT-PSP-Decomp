/* GT PSP EBOOT 0x0036ea1c - store word field at +0x4d0. */
#include "c2_leaves.h"

void c2_leaf_set_field_0036ea1c(C2LeafU32_04d0 *self, u32 value)
{
    self->value = value;
}

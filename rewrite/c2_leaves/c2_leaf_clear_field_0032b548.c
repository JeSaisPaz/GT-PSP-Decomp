/* GT PSP EBOOT 0x0032b548 - clear word field at +0x8f8. */
#include "c2_leaves.h"

void c2_leaf_clear_field_0032b548(C2LeafU32_08f8 *self)
{
    self->value = 0u;
}

/* GT PSP EBOOT 0x0035dbc8 - clear word field at +0x0. */
#include "c2_leaves.h"

void c2_leaf_clear_field_0035dbc8(C2LeafU32_0000 *self)
{
    self->value = 0u;
}

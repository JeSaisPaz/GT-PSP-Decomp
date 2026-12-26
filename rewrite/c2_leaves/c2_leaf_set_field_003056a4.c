/* GT PSP EBOOT 0x003056a4 - store word field at +0x24. */
#include "c2_leaves.h"

void c2_leaf_set_field_003056a4(C2LeafU32_0024 *self, u32 value)
{
    self->value = value;
}

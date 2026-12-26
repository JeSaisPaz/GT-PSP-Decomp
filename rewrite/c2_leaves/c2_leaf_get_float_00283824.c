/* GT PSP EBOOT 0x00283824 - load float field at +0x14. */
#include "c2_leaves.h"

float c2_leaf_get_float_00283824(C2LeafFloat_0014 *self)
{
    return self->value;
}

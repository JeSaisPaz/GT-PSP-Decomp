/* GT PSP EBOOT 0x00153b18 - clear owner+0x60E..+0x614 fields. */
#include "r3_leaves.h"

void leaf_00153b18_owner_clear_60e(R3CarHolder *self)
{
    R3CarPhysics *object = GT_LOAD_P(R3CarPhysics, self->car);
    object->byte_60F = 0u;
    object->field_610 = 0u;
    object->field_614 = 0u;
    object->byte_60E = 0u;
}

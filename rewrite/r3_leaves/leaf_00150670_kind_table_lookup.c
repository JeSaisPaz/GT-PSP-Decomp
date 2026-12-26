/* GT PSP EBOOT 0x00150670 - kind table indexed by byte +0x2D. */
#include "r3_leaves.h"

u32 leaf_00150670_kind_table_lookup(R3TransformRecord *self)
{
    return r3_hot_data_004da148[self->kind_2D];
}

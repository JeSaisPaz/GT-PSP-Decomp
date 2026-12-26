/* GT PSP EBOOT 0x001505bc - reset the record fields (handles -1, scale 1.0, rest zero). */
#include "r3_leaves.h"

void leaf_001505bc_record_reset(R3TransformRecord *self)
{
    u32 i;
    self->tag_30 = 0xFFFFFFFFu;
    self->tag_34 = 0xFFFFFFFFu;
    self->scale_20 = 1.0f;
    self->flags_2F = 0u;
    for (i = 0u; i < 8u; ++i)
        self->matrix_00[i] = 0.0f;
    self->mask_24 = 0u;
    self->half_28 = 0u;
    self->half_2A = 0u;
    self->byte_2C = 0u;
    self->kind_2D = 0u;
    self->byte_2E = 0u;
}

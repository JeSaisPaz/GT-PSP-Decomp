/* GT PSP EBOOT 0x00159CB8 - scaled u16 table entry at +0x2b4 indexed by index. */
#include "r3_leaves.h"

u32 leaf_00159cb8_scaled_table_2b4(const R3ScaledTableHolder *self, u32 index)
{
    const float scale = GT_LOAD_P(R3ScaleFactor, self->scale_14)->scale_08;
    u32 value = (u32)GT_LOAD_P(R3LookupTable, self->table_0C)->entries_2A6[7u + index];
    if (scale != 1.0f)
        value = (u32)r3_trunc_f32(r3_mul(scale, (float)value));
    return value;
}

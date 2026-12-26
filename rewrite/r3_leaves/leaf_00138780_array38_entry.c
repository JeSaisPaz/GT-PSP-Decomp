/* GT PSP EBOOT 0x00138780 - pointer to stride-0x38 array entry. */
#include "r3_leaves.h"

R3WheelConfig *leaf_00138780_array38_entry(R3LeafArrayHolder *self, u32 index)
{
    return &GT_LOAD_P(R3WheelConfig, self->array)[index];
}

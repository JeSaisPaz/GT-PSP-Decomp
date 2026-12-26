/* GT PSP EBOOT 0x001514a8 - per-wheel vector record in the array at holder+0x14. */
#include "r3_leaves.h"

R3WheelVectorData *leaf_001514a8_array24_entry(R3WheelVectorHolder *self, u32 index)
{
    return &GT_LOAD_P(R3WheelVectorArray, self->array)->elements[index];
}

/* GT PSP EBOOT 0x0014B1A0 - reciprocal table value for index-1, clamped to the ninth entry. */
#include "r3_batch.h"

float leaf_0014b1a0_table_value(u32 index_in)
{
    u32 index = index_in - 1u;

    if (!(index < 10u))
        index = 9u;
    return r3_hot_data_004eef2c[(s32) index];
}

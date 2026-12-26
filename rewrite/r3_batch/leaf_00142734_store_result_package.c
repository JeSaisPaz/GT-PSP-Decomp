/* GT PSP EBOOT 0x00142734 - store the half and two words into the result record and clear bytes 2/3. */
#include "r3_batch.h"

u32 leaf_00142734_store_result_package(R3StoreResult *self, u32 half_value, u32 word4_value, u32 word8_value)
{
    u32 both = batch_00142710_store_half_return_one(self, half_value);
    u32 last;

    both &= batch_0014271c_store_word4_return_one(self, word4_value);
    last = batch_00142728_store_word8_return_one(self, word8_value);
    both = both > 0u ? 1u : 0u;
    self->byte_03 = 0u;
    self->byte_02 = 0u;
    return both & last;
}

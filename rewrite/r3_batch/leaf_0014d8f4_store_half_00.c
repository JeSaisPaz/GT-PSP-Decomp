/* GT PSP EBOOT 0x0014D8F4 - store value as the first halfword of the pair. */
#include "r3_batch.h"

void leaf_0014d8f4_store_half_00(R3HalfPair *self, u32 value)
{
    self->first_00 = (u16)value;
}

/* GT PSP EBOOT 0x0014D904 - store value as the second halfword of the pair. */
#include "r3_batch.h"

void leaf_0014d904_store_half_02(R3HalfPair *self, u32 value)
{
    self->second_02 = (u16)value;
}

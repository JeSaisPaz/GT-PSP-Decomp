/* GT PSP EBOOT 0x00142710 - store halfword at out and return 1. */
#include "r3_batch.h"

u32 batch_00142710_store_half_return_one(R3StoreResult *out, u32 value)
{
    out->half_00 = (u16)value;
    return 1u;
}

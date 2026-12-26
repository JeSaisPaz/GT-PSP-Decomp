/* GT PSP EBOOT 0x00142728 - store word at out+8 and return 1. */
#include "r3_batch.h"

u32 batch_00142728_store_word8_return_one(R3StoreResult *out, u32 value)
{
    out->word_08 = value;
    return 1u;
}

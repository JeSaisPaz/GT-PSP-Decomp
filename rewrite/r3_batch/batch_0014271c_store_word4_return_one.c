/* GT PSP EBOOT 0x0014271C - store word at out+4 and return 1. */
#include "r3_batch.h"

u32 batch_0014271c_store_word4_return_one(R3StoreResult *out, u32 value)
{
    out->word_04 = value;
    return 1u;
}

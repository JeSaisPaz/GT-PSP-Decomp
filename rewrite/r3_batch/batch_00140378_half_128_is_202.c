/* GT PSP EBOOT 0x00140378 - whether the u16 at +0x128 is 0x202. */
#include "r3_batch.h"

u32 batch_00140378_half_128_is_202(R3CarSetup *self)
{
    return self->word_128 == 0x202u ? 1u : 0u;
}

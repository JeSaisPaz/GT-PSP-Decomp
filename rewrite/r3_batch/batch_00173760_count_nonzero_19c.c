/* GT PSP EBOOT 0x00173760 - count non-zero words at self+0x19C..+0x1A8. */
#include "r3_batch.h"

u32 batch_00173760_count_nonzero_19c(R3UpdateContext *self)
{
    u32 count = 0u;
    u32 i;
    for (i = 0u; i < 4u; ++i) {
        if (self->tail_words_19C[i] != 0u)
            count += 1u;
    }
    return count;
}

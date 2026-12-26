/* GT PSP EBOOT 0x001553B8 - clear three word slots at +0x7C and +0x8C stride 4. */
#include "r3_batch.h"

void batch_001553b8_clear_slots_7c_8c(R3CarEntryPacket *self)
{
    u32 i;
    for (i = 0u; i < 3u; ++i) {
        self->words_7C[i] = 0u;
        self->words_8C[i] = 0u;
    }
}

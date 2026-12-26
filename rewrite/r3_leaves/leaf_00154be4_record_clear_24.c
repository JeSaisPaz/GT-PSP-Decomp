/* GT PSP EBOOT 0x00154be4 - clear record fields +0x24..+0x5F (56 = -11 tag). */
#include "r3_leaves.h"

void leaf_00154be4_record_clear_24(R3RaceGroup *self)
{
    u32 k;
    self->tag_5C = 0xFFFFFFF5u;
    self->word_28 = 0u;
    self->word_24 = 0u;
    for (k = 0u; k < 12u; ++k)
        self->words_2C[k] = 0u;
}

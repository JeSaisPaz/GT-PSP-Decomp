/* GT PSP EBOOT 0x001542f8 - reset self fields; byte +0x14 set to 1. */
#include "r3_leaves.h"

void leaf_001542f8_state_reset_fields(R3CarSubBlock *self)
{
    u32 i;
    for (i = 0u; i < 8u; ++i)
        self->words[i] = 0u;
    self->flag_14 = 1u;
}

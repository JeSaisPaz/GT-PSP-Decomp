/* GT PSP EBOOT 0x0015aa38 - whether the byte at +0x68 is non-zero. */
#include "r3_leaves.h"

u32 leaf_0015aa38_self_byte68_set(R3CarSetupFlags *self)
{
    return self->flag_68 != 0u ? 1u : 0u;
}

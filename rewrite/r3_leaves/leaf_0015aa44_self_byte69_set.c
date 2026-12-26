/* GT PSP EBOOT 0x0015aa44 - whether the byte at +0x69 is non-zero. */
#include "r3_leaves.h"

u32 leaf_0015aa44_self_byte69_set(R3CarSetupFlags *self)
{
    return self->flag_69 != 0u ? 1u : 0u;
}

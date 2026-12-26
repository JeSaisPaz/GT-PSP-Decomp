/* GT PSP EBOOT 0x0015D4A8 - true when the state flag at +0x14 or the byte at +0x48 is set. */
#include "r3_leaves.h"

u32 leaf_0015d4a8_flag_or_check(const R3WidgetState *self)
{
    u32 value = (u32)r3_fn_0015d474(self);
    return (value | (u32)self->flag_48) != 0u;
}

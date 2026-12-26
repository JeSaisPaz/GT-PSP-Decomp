/* GT PSP EBOOT 0x0015D47C - set state flag +0x14 via 0x15D468 then flag +0x48, returning 1. */
#include "r3_leaves.h"

u32 leaf_0015d47c_mark_flag_14_48(R3WidgetState *self)
{
    (void)r3_fn_0015d468(self);
    self->flag_48 = 1;
    return 1u;
}

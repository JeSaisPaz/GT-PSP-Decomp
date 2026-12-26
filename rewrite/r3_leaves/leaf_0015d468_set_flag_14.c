/* GT PSP EBOOT 0x0015D468 - set state flag at +0x14 and return 1. */
#include "r3_leaves.h"

u32 leaf_0015d468_set_flag_14(R3WidgetState *self)
{
    self->flag_14 = 1;
    return 1u;
}

/* GT PSP EBOOT 0x0016fcc4 - set byte +0x14 to 1 and return 1. */
#include "r3_leaves.h"

void leaf_0016fcc4_store_byte14_one(R3WidgetState *self)
{
    self->flag_14 = 1u;
}

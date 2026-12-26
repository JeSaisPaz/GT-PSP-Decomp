/* GT PSP EBOOT 0x001748a8 - word(+0x80) + 8*(word(+0x7C)-word(+0x74)) - word(+0x78). */
#include "r3_leaves.h"

u32 leaf_001748a8_pointer_delta(R3UpdateContext *self)
{
    u32 delta = (self->pool_7C - self->pool_74) << 3;
    return self->pool_80 + delta - self->pool_78;
}

/* GT PSP EBOOT 0x00150618 - remap kind +0x2D when bit 1 of +0x2F is set. */
#include "r3_leaves.h"

u32 leaf_00150618_kind_remap(R3TransformRecord *self)
{
    u32 kind = self->kind_2D;
    u32 result = kind;
    if ((self->flags_2F & 2u) != 0u && kind < 13u) {
        u32 bit = 1u << kind;
        if ((bit & 0x81u) != 0u)
            result = 0x14u;
        else if ((bit & 0x1C02u) != 0u)
            result = 0x15u;
        else if ((bit & 0x200u) != 0u)
            result = 0x16u;
    }
    return result;
}

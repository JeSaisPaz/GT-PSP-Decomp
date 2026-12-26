/* GT PSP EBOOT 0x00140418 - when the setup is valid and bytes +0x12C/+0x12D differ, clamp and remap +0x12A. */
#include "r3_leaves.h"

u32 leaf_00140418_compare_and_remap(R3CarSetup *self)
{
    u8 first;
    u8 second;

    if (r3_fn_00140378(self) == 0u)
        return 0u;
    second = self->byte_12D;
    first = self->byte_12C;
    if (second == first)
        return 0u;
    r3_fn_001403bc(&first, &second);
    return r3_fn_00140388((u32)self->byte_12A, (u32)first, (u32)second, 5u);
}

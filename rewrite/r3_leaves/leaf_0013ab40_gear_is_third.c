/* GT PSP EBOOT 0x0013ab40 - whether the byte at +0x11 is 3. */
#include "r3_leaves.h"

u32 leaf_0013ab40_gear_is_third(R3GearProfile *self)
{
    return self->mode_11 == 3u ? 1u : 0u;
}

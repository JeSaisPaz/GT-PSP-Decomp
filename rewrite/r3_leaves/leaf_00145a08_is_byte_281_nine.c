/* GT PSP EBOOT 0x00145a08 - whether the byte at +0x281 is 9. */
#include "r3_leaves.h"

u32 leaf_00145a08_is_byte_281_nine(R3CarSpec *self)
{
    return self->gear_profile.mode_11 == 9u ? 1u : 0u;
}

/* GT PSP EBOOT 0x00149040 - byte at +0xC. */
#include "r3_leaves.h"

u32 leaf_00149040_record_byte_c(R3RaceGroup *self)
{
    return self->flag_0C;
}

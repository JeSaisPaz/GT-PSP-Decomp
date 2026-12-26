/* GT PSP EBOOT 0x00145A18 - raise the setup byte +0x3C to the limit when byte +0x158 is 9 and +0x28 is low. */
#include "r3_batch.h"

void leaf_00145a18_slot_limit_check(R3CarSetup *self)
{
    if (r3_fn_001459f8(self) != 0u) {
        if (self->byte_3C == 0u) {
            u32 limit = r3_hot_data_004da092;
            if (self->byte_28 < limit)
                self->byte_3C = (u8)limit;
        }
    }
}

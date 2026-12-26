/* GT PSP EBOOT 0x0015E918 - initialize the locked channel state. */
#include "r3_rows.h"

void leaf_0015e918_init_channel(R3LockedContext *self, u32 unused, u32 value)
{
    u8 scratch[16];

    (void)unused;
    r3_fn_003e03b0(self, gt_ptr_from_u32(unused));
    r3_fn_003dffb4(&self->data_08, self->words_00[0], value, scratch);
    self->data_08.value_34 = r3_fn_003dfb38(&self->data_08, 0x80u);
    r3_fn_00324d34(&self->lock_40);
}

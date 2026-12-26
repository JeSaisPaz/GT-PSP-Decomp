/* GT PSP EBOOT 0x0015E64C - locked dispatch when returned word matches +0x3C. */
#include "r3_rows.h"

u32 leaf_0015e64c_try_dispatch(R3LockedContext *self, u32 value)
{
    r3_fn_00330888(&self->lock_40);
    r3_fn_003e0120(&self->data_08, value);
    u32 state = r3_fn_003dfb38(&self->data_08, 0x80u);
    if (state == self->data_08.value_34)
        r3_fn_00330ca0(&self->lock_40);
    return r3_fn_00330b24(&self->lock_40);
}

/* GT PSP EBOOT 0x0015E5E0 - queued call under the object lock at +0x40. */
#include "r3_rows.h"

u32 leaf_0015e5e0_locked_call(R3LockedContext *self, u32 a, u32 b)
{
    u32 result;

    r3_fn_00330888(&self->lock_40);
    result = r3_fn_003e00ac(&self->data_08, a, b);
    r3_fn_00330b24(&self->lock_40);
    return result;
}

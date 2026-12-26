/* GT PSP EBOOT 0x00007bf4 - set a byte flag on the subobject under the lock. */
#include "r1_core.h"

u32 wrap_scekernellocklw_caller_7bf4(GtCoreReserveState *self, u32 flag)
{
    core_lock_003304e0(self);
    core_lock_set_000653c4(self->field_30, flag & 0xffu);
    return core_unlock_0033057c(self);
}

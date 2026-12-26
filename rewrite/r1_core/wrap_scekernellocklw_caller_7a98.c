/* GT PSP EBOOT 0x00007a98 - apply a value to the state's subobject under the lock. */
#include "r1_core.h"

u32 wrap_scekernellocklw_caller_7a98(GtCoreReserveState *self, u32 value)
{
    core_lock_003304e0(self);
    core_lock_apply_0006578c(self->field_30, value);
    return core_unlock_0033057c(self);
}

/* GT PSP EBOOT 0x00007b38 - query a subobject under the lock with values through two pointers. */
#include "r1_core.h"

u32 wrap_scekernellocklw_caller_7b38(GtCoreReserveState *self, u32 *p, u32 *q)
{
    u32 result;

    core_lock_003304e0(self);
    result = core_lock_query_000653cc(self->field_30, *p, *q);
    core_unlock_0033057c(self);
    return result;
}

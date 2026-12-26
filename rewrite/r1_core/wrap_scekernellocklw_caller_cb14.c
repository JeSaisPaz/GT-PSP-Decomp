/* GT PSP EBOOT 0x0001cb14 - under the global lwmutex, return the held 0x4deadc object only if it still has references (+4 word nonzero), otherwise null. */
#include "r1_core.h"

GtObjectPrefix *wrap_scekernellocklw_caller_cb14(void)
{
    GtObjectPrefix *old;
    GtObjectPrefix *result;

    core_mutex_lock_003304e0(r1_core_lwmutex_004deae0);
    old = GT_LOAD_P(GtObjectPrefix, r1_core_holder_004deadc);
    if (old != 0 && old->strong_refs != 0u)
        result = old;
    else
        result = 0;
    core_mutex_unlock_0033057c(r1_core_lwmutex_004deae0);
    return result;
}

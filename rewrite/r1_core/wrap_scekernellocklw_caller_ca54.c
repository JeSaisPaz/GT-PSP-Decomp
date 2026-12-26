/* GT PSP EBOOT 0x0001ca54 - under the global lwmutex, swap the held 0x4deadc object: retain the new object, release the old, then store the new. */
#include "r1_core.h"

void wrap_scekernellocklw_caller_ca54(GtObjectPrefix *new_object)
{
    core_mutex_lock_003304e0(r1_core_lwmutex_004deae0);
    if (new_object != 0)
        core_ref_retain_00257a08(new_object);
    if (GT_LOAD_P(GtObjectPrefix, r1_core_holder_004deadc) != 0)
        core_ref_release_00257930(GT_LOAD_P(GtObjectPrefix, r1_core_holder_004deadc));
    GT_STORE_P(r1_core_holder_004deadc , new_object);
    core_mutex_unlock_0033057c(r1_core_lwmutex_004deae0);
}

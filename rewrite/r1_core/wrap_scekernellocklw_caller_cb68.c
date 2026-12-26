/* GT PSP EBOOT 0x0001cb68 - under the global lwmutex, swap the held 0x4dead8 object: retain the new object, release the old, then store the new. */
#include "r1_core.h"

u32 wrap_scekernellocklw_caller_cb68(GtObjectPrefix *new_object)
{
    core_mutex_lock_003304e0(r1_core_lwmutex_004deae0);
    if (new_object != 0)
        core_ref_retain_00257a08(new_object);
    if (GT_LOAD_P(GtObjectPrefix, r1_core_holder_004dead8) != 0)
        core_ref_release_00257930(GT_LOAD_P(GtObjectPrefix, r1_core_holder_004dead8));
    GT_STORE_P(r1_core_holder_004dead8 , new_object);
    return core_mutex_unlock_0033057c(r1_core_lwmutex_004deae0);
}

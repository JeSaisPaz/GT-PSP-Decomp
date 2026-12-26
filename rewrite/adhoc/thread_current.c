/* GT PSP EBOOT 0x0025dc18 - resolve the current thread holder. */
#include "adhoc.h"

void adhoc_thread_current(void *out_slot, void *src_slot)
{
    gt_holder_copy_thunk2(out_slot, &gt_holder_null_004f2ed8);
    gt_thread_resolve_current_25db0c(out_slot, src_slot);
}

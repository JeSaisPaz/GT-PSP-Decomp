/* GT PSP EBOOT 0x0025eab8 - allocate and construct a new thread object. */
#include "adhoc.h"

void adhoc_thread_new(void *out_slot)
{
    GtAdhocThread *thread GT_SLOT_INIT;

    thread = (GtAdhocThread *)gt_alloc(0x5c, 4);
    adhoc_thread_ctor(thread);
    gt_holder_copy_thunk2(out_slot, &thread);
}

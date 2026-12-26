/* GT PSP EBOOT 0x0025de58 - current thread alive flag as a bool holder. */
#include "adhoc.h"

u32 adhoc_thread_is_alive(void *out_slot, void *src_slot)
{
    GtAdhocObject *thread GT_SLOT_INIT;
    GtAdhocThread *frame;
    GtAdhocObject *result GT_SLOT_INIT;

    thread = 0;
    adhoc_thread_current(&thread, src_slot);
    if (thread == 0)
        gt_assert_fail(s_HThread_004ac2d0);
    frame = (GtAdhocThread *)(void *)thread;
    result = 0;
    gt_value_new_bool(&result, frame->state != 0);
    if (out_slot != (void *)&result)
        gt_holder_assign(out_slot, result);
    gt_holder_release(&result);
    return gt_holder_release(&thread);
}

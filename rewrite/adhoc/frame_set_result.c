/* GT PSP EBOOT 0x0025de3c - set the frame result holder from a holder slot. */
#include "adhoc.h"

void adhoc_frame_set_result(GtAdhocThread *f, void *value_slot)
{
    GT_PTR32(GtAdhocObject) *slot;

    if ((void *)&f->result == value_slot)
        return;
    slot = (GT_PTR32(GtAdhocObject) *)(void *)value_slot;
    gt_holder_assign(&f->result, GT_LOAD_P(GtAdhocObject, *slot));
}

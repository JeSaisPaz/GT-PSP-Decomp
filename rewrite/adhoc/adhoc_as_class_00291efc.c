/* GT PSP EBOOT 0x00291efc - as-class wrapper: reset output, then cast source. */
#include "adhoc.h"

void adhoc_as_class_00291efc(void *out_slot, void *source_slot);
extern void gt_holder_copy_inst_00272ab4(void *out_slot, void *src_slot);
extern u32 adhoc_cast_00291e4c(void *out_slot, void *source_slot);

void adhoc_as_class_00291efc(void *out_slot, void *source_slot)
{
    gt_holder_copy_inst_00272ab4(out_slot, &gt_holder_null_004f2ed8);
    (void)adhoc_cast_00291e4c(out_slot, source_slot);
}

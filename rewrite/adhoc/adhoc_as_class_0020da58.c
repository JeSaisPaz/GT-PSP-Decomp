/* GT PSP EBOOT 0x0020da58 - as-class wrapper: reset output, then cast source. */
#include "adhoc.h"

void adhoc_as_class_0020da58(void *out_slot, void *source_slot);
extern void gt_holder_copy_inst_00161854(void *out_slot, void *src_slot);
extern u32 adhoc_cast_0020d878(void *out_slot, void *source_slot);

void adhoc_as_class_0020da58(void *out_slot, void *source_slot)
{
    gt_holder_copy_inst_00161854(out_slot, &gt_holder_null_004f2ed8);
    (void)adhoc_cast_0020d878(out_slot, source_slot);
}

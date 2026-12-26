/* GT PSP EBOOT 0x001f3e5c - as-class wrapper: reset output, then cast source. */
#include "adhoc.h"

void adhoc_as_class_001f3e5c(void *out_slot, void *source_slot);
extern void gt_holder_copy_inst_001d4a60(void *out_slot, void *src_slot);
extern u32 adhoc_cast_001f3db0(void *out_slot, void *source_slot);

void adhoc_as_class_001f3e5c(void *out_slot, void *source_slot)
{
    gt_holder_copy_inst_001d4a60(out_slot, &gt_holder_null_004f2ed8);
    (void)adhoc_cast_001f3db0(out_slot, source_slot);
}

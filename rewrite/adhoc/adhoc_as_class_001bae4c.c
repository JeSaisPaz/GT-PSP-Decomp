/* GT PSP EBOOT 0x001bae4c - as-class wrapper: reset output, then cast source. */
#include "adhoc.h"

void adhoc_as_class_001bae4c(void *out_slot, void *source_slot);
extern void gt_holder_copy_inst_001dd19c(void *out_slot, void *src_slot);
extern u32 adhoc_cast_001bada0(void *out_slot, void *source_slot);

void adhoc_as_class_001bae4c(void *out_slot, void *source_slot)
{
    gt_holder_copy_inst_001dd19c(out_slot, &gt_holder_null_004f2ed8);
    (void)adhoc_cast_001bada0(out_slot, source_slot);
}

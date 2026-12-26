/* GT PSP EBOOT 0x001ee518 - as-class wrapper: reset output, then cast source. */
#include "adhoc.h"

void adhoc_as_class_001ee518(void *out_slot, void *source_slot);
extern void gt_holder_copy_inst_001dd19c(void *out_slot, void *src_slot);
extern u32 adhoc_cast_001ee40c(void *out_slot, void *source_slot);

void adhoc_as_class_001ee518(void *out_slot, void *source_slot)
{
    gt_holder_copy_inst_001dd19c(out_slot, &gt_holder_null_004f2ed8);
    (void)adhoc_cast_001ee40c(out_slot, source_slot);
}

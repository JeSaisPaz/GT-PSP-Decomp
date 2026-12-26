/* GT PSP EBOOT 0x001e1e50 - as-class wrapper: reset output, then cast source. */
#include "adhoc.h"

void adhoc_as_class_001e1e50(void *out_slot, void *source_slot);
extern void gt_holder_copy_inst_00196e08(void *out_slot, void *src_slot);
extern u32 adhoc_cast_001e1ab0(void *out_slot, void *source_slot);

void adhoc_as_class_001e1e50(void *out_slot, void *source_slot)
{
    gt_holder_copy_inst_00196e08(out_slot, &gt_holder_null_004f2ed8);
    (void)adhoc_cast_001e1ab0(out_slot, source_slot);
}

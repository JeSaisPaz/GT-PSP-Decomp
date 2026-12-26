/* GT PSP EBOOT 0x001b61e4 - as-class wrapper: reset output, then cast source. */
#include "adhoc.h"

void adhoc_as_class_001b61e4(void *out_slot, void *source_slot);
extern void gt_holder_copy_inst_001f9ab0(void *out_slot, void *src_slot);
extern u32 adhoc_cast_001b6138(void *out_slot, void *source_slot);

void adhoc_as_class_001b61e4(void *out_slot, void *source_slot)
{
    gt_holder_copy_inst_001f9ab0(out_slot, &gt_holder_null_004f2ed8);
    (void)adhoc_cast_001b6138(out_slot, source_slot);
}

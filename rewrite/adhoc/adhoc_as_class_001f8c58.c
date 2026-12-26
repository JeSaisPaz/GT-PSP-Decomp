/* GT PSP EBOOT 0x001f8c58 - as-class wrapper: reset output, then cast source. */
#include "adhoc.h"

void adhoc_as_class_001f8c58(void *out_slot, void *source_slot);
extern void gt_holder_copy_inst_001b6c44(void *out_slot, void *src_slot);
extern u32 adhoc_cast_001f8ae4(void *out_slot, void *source_slot);

void adhoc_as_class_001f8c58(void *out_slot, void *source_slot)
{
    gt_holder_copy_inst_001b6c44(out_slot, &gt_holder_null_004f2ed8);
    (void)adhoc_cast_001f8ae4(out_slot, source_slot);
}

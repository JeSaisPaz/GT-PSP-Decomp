/* GT PSP EBOOT 0x001bf9d4 - as-class wrapper: reset output, then cast source. */
#include "adhoc.h"

void adhoc_as_class_001bf9d4(void *out_slot, void *source_slot);
extern void gt_holder_copy_inst_00161854(void *out_slot, void *src_slot);
extern u32 adhoc_cast_001bf928(void *out_slot, void *source_slot);

void adhoc_as_class_001bf9d4(void *out_slot, void *source_slot)
{
    gt_holder_copy_inst_00161854(out_slot, &gt_holder_null_004f2ed8);
    (void)adhoc_cast_001bf928(out_slot, source_slot);
}

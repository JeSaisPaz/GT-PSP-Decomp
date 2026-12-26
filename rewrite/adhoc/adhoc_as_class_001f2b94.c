/* GT PSP EBOOT 0x001f2b94 - as-class wrapper: reset output, then cast source. */
#include "adhoc.h"

void adhoc_as_class_001f2b94(void *out_slot, void *source_slot);
extern void gt_holder_copy_inst_0020bd20(void *out_slot, void *src_slot);
extern u32 adhoc_cast_001f2ae8(void *out_slot, void *source_slot);

void adhoc_as_class_001f2b94(void *out_slot, void *source_slot)
{
    gt_holder_copy_inst_0020bd20(out_slot, &gt_holder_null_004f2ed8);
    (void)adhoc_cast_001f2ae8(out_slot, source_slot);
}

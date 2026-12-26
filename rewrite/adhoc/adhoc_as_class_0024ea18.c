/* GT PSP EBOOT 0x0024ea18 - as-class wrapper: reset output, then cast source. */
#include "adhoc.h"

void adhoc_as_class_0024ea18(void *out_slot, void *source_slot);
extern void gt_holder_copy_inst_002780d8(void *out_slot, void *src_slot);
extern u32 adhoc_cast_0024e96c(void *out_slot, void *source_slot);

void adhoc_as_class_0024ea18(void *out_slot, void *source_slot)
{
    gt_holder_copy_inst_002780d8(out_slot, &gt_holder_null_004f2ed8);
    (void)adhoc_cast_0024e96c(out_slot, source_slot);
}

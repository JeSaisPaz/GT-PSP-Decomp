/* GT PSP EBOOT 0x001c962c - as-class wrapper: reset output, then cast source. */
#include "adhoc.h"

void adhoc_as_class_001c962c(void *out_slot, void *source_slot);
extern void gt_holder_copy_inst_0019137c(void *out_slot, void *src_slot);
extern u32 adhoc_cast_001c9580(void *out_slot, void *source_slot);

void adhoc_as_class_001c962c(void *out_slot, void *source_slot)
{
    gt_holder_copy_inst_0019137c(out_slot, &gt_holder_null_004f2ed8);
    (void)adhoc_cast_001c9580(out_slot, source_slot);
}

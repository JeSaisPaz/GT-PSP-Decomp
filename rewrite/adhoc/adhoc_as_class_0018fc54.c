/* GT PSP EBOOT 0x0018fc54 - as-class wrapper: reset output, then cast source. */
#include "adhoc.h"

void adhoc_as_class_0018fc54(void *out_slot, void *source_slot);
extern void gt_holder_copy_inst_00209868(void *out_slot, void *src_slot);
extern u32 adhoc_cast_0018f928(void *out_slot, void *source_slot);

void adhoc_as_class_0018fc54(void *out_slot, void *source_slot)
{
    gt_holder_copy_inst_00209868(out_slot, &gt_holder_null_004f2ed8);
    (void)adhoc_cast_0018f928(out_slot, source_slot);
}

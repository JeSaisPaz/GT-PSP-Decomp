/* GT PSP EBOOT 0x002566e4 - as-class wrapper: reset output, then cast source. */
#include "adhoc.h"

void adhoc_as_class_002566e4(void *out_slot, void *source_slot);
extern void gt_holder_copy_inst_0024eab0(void *out_slot, void *src_slot);
extern u32 adhoc_cast_00256638(void *out_slot, void *source_slot);

void adhoc_as_class_002566e4(void *out_slot, void *source_slot)
{
    gt_holder_copy_inst_0024eab0(out_slot, &gt_holder_null_004f2ed8);
    (void)adhoc_cast_00256638(out_slot, source_slot);
}

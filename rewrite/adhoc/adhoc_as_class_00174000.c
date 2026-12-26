/* GT PSP EBOOT 0x00174000 - as-class wrapper: reset output, then cast source. */
#include "adhoc.h"

void adhoc_as_class_00174000(void *out_slot, void *source_slot);
extern void gt_holder_copy_inst_00272ab4(void *out_slot, void *src_slot);
extern u32 adhoc_cast_00173f54(void *out_slot, void *source_slot);

void adhoc_as_class_00174000(void *out_slot, void *source_slot)
{
    gt_holder_copy_inst_00272ab4(out_slot, &gt_holder_null_004f2ed8);
    (void)adhoc_cast_00173f54(out_slot, source_slot);
}

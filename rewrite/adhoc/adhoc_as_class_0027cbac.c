/* GT PSP EBOOT 0x0027cbac - as-class wrapper: reset output, then cast source. */
#include "adhoc.h"

void adhoc_as_class_0027cbac(void *out_slot, void *source_slot);
extern void gt_holder_copy_inst_00272ab4(void *out_slot, void *src_slot);
extern u32 adhoc_cast_0027caa0(void *out_slot, void *source_slot);

void adhoc_as_class_0027cbac(void *out_slot, void *source_slot)
{
    gt_holder_copy_inst_00272ab4(out_slot, &gt_holder_null_004f2ed8);
    (void)adhoc_cast_0027caa0(out_slot, source_slot);
}

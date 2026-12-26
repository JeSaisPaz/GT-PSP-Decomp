/* GT PSP EBOOT 0x002850dc - as-class wrapper: reset output, then cast source. */
#include "adhoc.h"

void adhoc_as_class_002850dc(void *out_slot, void *source_slot);
extern void gt_holder_copy_inst_0026de10(void *out_slot, void *src_slot);
extern u32 adhoc_cast_00285030(void *out_slot, void *source_slot);

void adhoc_as_class_002850dc(void *out_slot, void *source_slot)
{
    gt_holder_copy_inst_0026de10(out_slot, &gt_holder_null_004f2ed8);
    (void)adhoc_cast_00285030(out_slot, source_slot);
}

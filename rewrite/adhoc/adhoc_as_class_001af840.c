/* GT PSP EBOOT 0x001af840 - as-class wrapper: reset output, then cast source. */
#include "adhoc.h"

void adhoc_as_class_001af840(void *out_slot, void *source_slot);
extern void gt_holder_copy_inst_001fd3d0(void *out_slot, void *src_slot);
extern u32 adhoc_cast_001af744(void *out_slot, void *source_slot);

void adhoc_as_class_001af840(void *out_slot, void *source_slot)
{
    gt_holder_copy_inst_001fd3d0(out_slot, &gt_holder_null_004f2ed8);
    (void)adhoc_cast_001af744(out_slot, source_slot);
}

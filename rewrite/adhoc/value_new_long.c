/* GT PSP EBOOT 0x00259ee8 - allocate and wrap a long value holder. */
#include "adhoc.h"

void gt_value_new_ulong(GT_PTR32(GtAdhocObject) *out_slot, void *unused, u32 lo, u32 hi)
{
    GtAdhocLongValue *obj;
    GtAdhocObject *tmp GT_SLOT_INIT;
    u64 value;

    (void)unused;
    obj = (GtAdhocLongValue *)gt_alloc(0x20, 4);
    value = ((u64)hi << 32) | lo;
    gt_construct_long_002597a0(obj, value);
    tmp = (GtAdhocObject *)(void *)obj;
    gt_holder_copy_thunk2(out_slot, &tmp);
}

/* GT PSP EBOOT 0x00293a6c - allocate and wrap a bool value holder. */
#include "adhoc.h"

void gt_value_new_bool(void *out_slot, u32 value)
{
    GtAdhocBoolValue *obj;
    GtAdhocObject *tmp GT_SLOT_INIT;

    obj = (GtAdhocBoolValue *)gt_alloc(0x18, 4);
    gt_construct_bool_002933bc(obj, (u8) (value & 0xff));
    tmp = (GtAdhocObject *)(void *)obj;
    gt_holder_copy_thunk2(out_slot, &tmp);
}

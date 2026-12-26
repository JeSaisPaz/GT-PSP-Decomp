/* GT PSP EBOOT 0x00281b1c - allocate and wrap an integer value holder. */
#include "adhoc.h"

u32 gt_value_new_int(void *out_slot, u32 value)
{
    GtAdhocValue *obj;
    GtAdhocObject *tmp GT_SLOT_INIT;

    obj = (GtAdhocValue *)gt_alloc(0x18, 4);
    gt_construct_int_002814cc(obj, value);
    tmp = (GtAdhocObject *)(void *)obj;
    return gt_holder_copy_thunk2(out_slot, &tmp);
}

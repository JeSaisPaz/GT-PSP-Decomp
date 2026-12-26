/* GT PSP EBOOT 0x00283eec - allocate and wrap a float value holder. */
#include "adhoc.h"

void gt_value_new_float_bits(GT_PTR32(GtAdhocObject) *out_slot, float value)
{
    GtAdhocFloatValue *obj;
    GtAdhocObject *tmp GT_SLOT_INIT;

    obj = (GtAdhocFloatValue *)gt_alloc(0x18, 4);
    gt_construct_float_00283708(obj, value);
    tmp = (GtAdhocObject *)(void *)obj;
    gt_holder_copy_thunk2(out_slot, &tmp);
}

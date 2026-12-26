/* GT PSP EBOOT 0x00017c80 - strict self check returning 0 for a null/foreign object. */
#include "gtgarage.h"

s32 car_collection_self_check_strict(GtHValue *out, GT_PTR32(GtHObject) const *holder)
{
    GtHObject *obj;

    obj = GT_LOAD_P(GtHObject, *holder);
    if (obj != 0) {
        if (gt_hobject_is_instance(obj, car_collection_class_type()) != 0) {
            gt_hvalue_assign(out, GT_LOAD_P(GtHObject, *holder));
            return 1;
        }
    }
    return 0;
}

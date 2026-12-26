/* GT PSP EBOOT 0x00017cec - check that a script object is an MCarCollection instance. */
#include "gtgarage.h"

s32 car_collection_self_check(GtHValue *out, GT_PTR32(GtHObject) const *holder)
{
    GtHObject *obj;
    s32 ok;
    GtHValue fallback;

    obj = GT_LOAD_P(GtHObject, *holder);
    if (obj != 0) {
        ok = gt_hobject_is_instance(obj, car_collection_type_class());
        if (ok == 0) {
            gt_hvalue_undef(&fallback);
            if (GT_LOAD_P(GtHObject, fallback.object) != 0)
                gt_hvalue_assign(out, GT_LOAD_P(GtHObject, fallback.object));
            gt_hvalue_release(&fallback);
            return GT_LOAD_P(GtHObject, fallback.object) != 0 ? 1 : 0;
        }
    }
    gt_hvalue_assign(out, obj);
    return 1;
}

/* GT PSP EBOOT 0x00018d84 - create a default MCarCollection wrapper HValue. */
#include "gtgarage.h"

u32 car_collection_factory(GtHValue *out)
{
    GtHValue tmp;

    car_collection_factory_new(&tmp);
    gt_hvalue_assign(out, GT_LOAD_P(GtHObject, tmp.object));
    return gt_hvalue_release(&tmp);
}

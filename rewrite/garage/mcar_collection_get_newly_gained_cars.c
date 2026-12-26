/* GT PSP EBOOT 0x00019ca8 - MCarCollection.getNewlyGainedCars. */
#include "gtgarage.h"

u32 mcar_collection_get_newly_gained_cars(GtHValue *out, GtAdhocContext *ctx, s32 argc,
                                          GT_PTR32(GtHObject) *argv)
{
    GtCarCollectionData *c;
    GtHValue tmp;

    (void)argc;
    (void)argv;
    GT_CAR_COLLECTION_CORE(c, ctx);
    car_collection_make_newly_array(&tmp, c);
    gt_hvalue_assign(out, GT_LOAD_P(GtHObject, tmp.object));
    return gt_hvalue_release(&tmp);
}

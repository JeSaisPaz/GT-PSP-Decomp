/* GT PSP EBOOT 0x00019ad8 - MCarCollection.getRecentlyRodeCars. */
#include "gtgarage.h"

u32 mcar_collection_get_recently_rode_cars(GtHValue *out, GtAdhocContext *ctx, s32 argc,
                                            GT_PTR32(GtHObject) *argv)
{
    GtCarCollectionData *c;
    GtHValue tmp;

    (void)argc;
    (void)argv;
    GT_CAR_COLLECTION_CORE(c, ctx);
    car_collection_make_recent_array(&tmp, c);
    gt_hvalue_assign(out, GT_LOAD_P(GtHObject, tmp.object));
    return gt_hvalue_release(&tmp);
}

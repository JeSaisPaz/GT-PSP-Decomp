/* GT PSP EBOOT 0x0001b048 - MCarCollection.getMyCarCountEachMaker. */
#include "gtgarage.h"

u32 mcar_collection_get_my_car_count_each_maker(GtHValue *out, GtAdhocContext *ctx, s32 argc,
                                                 GT_PTR32(GtHObject) *argv)
{
    GtCarCollectionData *c;
    GtHValue tmp;

    (void)argc;
    (void)argv;
    GT_CAR_COLLECTION_CORE(c, ctx);
    car_collection_new_script(&tmp, c, 0);
    gt_hvalue_assign(out, GT_LOAD_P(GtHObject, tmp.object));
    return gt_hvalue_release(&tmp);
}

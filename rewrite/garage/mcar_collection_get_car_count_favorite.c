/* GT PSP EBOOT 0x0001ad80 - MCarCollection.getCarCountFavorite. */
#include "gtgarage.h"

void mcar_collection_get_car_count_favorite(GtHValue *out, GtAdhocContext *ctx, s32 argc,
                                            GT_PTR32(GtHObject) *argv)
{
    GtCarCollectionData *c;

    (void)argc;
    (void)argv;
    GT_CAR_COLLECTION_CORE(c, ctx);
    GT_RETURN_INT(out, car_collection_favorite_count(c));
}

/* GT PSP EBOOT 0x0001acec - MCarCollection.getFavoriteSize. */
#include "gtgarage.h"

void mcar_collection_get_favorite_size(GtHValue *out, GtAdhocContext *ctx, s32 argc,
                                       GT_PTR32(GtHObject) *argv)
{
    GtCarCollectionData *c;

    (void)argc;
    (void)argv;
    GT_CAR_COLLECTION_CORE(c, ctx);
    (void)c;
    GT_RETURN_INT(out, car_collection_favorite_size());
}

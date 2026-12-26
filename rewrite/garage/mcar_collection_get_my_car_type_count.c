/* GT PSP EBOOT 0x0001987c - MCarCollection.getMyCarTypeCount. */
#include "gtgarage.h"

void mcar_collection_get_my_car_type_count(GtHValue *out, GtAdhocContext *ctx, s32 argc,
                                           GT_PTR32(GtHObject) *argv)
{
    GtCarCollectionData *c;

    (void)argc;
    (void)argv;
    GT_CAR_COLLECTION_CORE(c, ctx);
    GT_RETURN_INT(out, c->my_car_type_count);
}

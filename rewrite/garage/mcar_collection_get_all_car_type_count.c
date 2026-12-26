/* GT PSP EBOOT 0x00019908 - MCarCollection.getAllCarTypeCount. */
#include "gtgarage.h"

void mcar_collection_get_all_car_type_count(GtHValue *out, GtAdhocContext *ctx, s32 argc,
                                            GT_PTR32(GtHObject) *argv)
{
    GtCarCollectionData *c;

    (void)argc;
    (void)argv;
    GT_CAR_COLLECTION_CORE(c, ctx);
    GT_RETURN_INT(out, c->record_count);
}

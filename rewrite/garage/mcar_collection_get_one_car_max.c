/* GT PSP EBOOT 0x000197ac - MCarCollection.getOneCarMax. */
#include "gtgarage.h"

void mcar_collection_get_one_car_max(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    (void)ctx;
    (void)argc;
    (void)argv;
    GT_RETURN_INT(out, 10);
}

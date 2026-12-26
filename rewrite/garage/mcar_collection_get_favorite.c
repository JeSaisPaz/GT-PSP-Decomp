/* GT PSP EBOOT 0x0001a7d0 - MCarCollection.getFavorite. */
#include "gtgarage.h"

void mcar_collection_get_favorite(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtCarCollectionData *c;
    u64 code;
    u32 colour;
    GtCarParameterHandle *h;
    GtHValue result;
    s32 kind;

    if (argc <= 0)
        return;
    GT_CAR_COLLECTION_CORE(c, ctx);
    kind = car_collection_parse_car_arg(c, argc, argv, &code, &colour);
    (void)kind;
    if ((u32)code == 0xffffffffu && (u32)(code >> 32) == 0xffffffffu) {
        GT_RETURN_BOOL(out, 0);
        return;
    }
    h = car_collection_get_favorite(c, 0, (u32)code, (u32)(code >> 32), colour);
    car_parameter_wrap_handle(&result, h, 0);
    gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    gt_hvalue_release(&result);
}

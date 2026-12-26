/* GT PSP EBOOT 0x0001aad0 - MCarCollection.pushFavorite. */
#include "gtgarage.h"

void mcar_collection_push_favorite(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtCarCollectionData *c;
    u64 code;
    u32 colour;
    s32 kind;
    u32 result;

    if (argc <= 0)
        return;
    GT_CAR_COLLECTION_CORE(c, ctx);
    kind = car_collection_parse_car_arg(c, argc, argv, &code, &colour);
    (void)kind;
    if ((u32)code == 0xffffffffu && (u32)(code >> 32) == 0xffffffffu) {
        GT_RETURN_BOOL(out, 0);
        return;
    }
    result = car_collection_push_favorite_obj(c, (u32)argc, (u32)code, (u32)(code >> 32), colour);
    GT_RETURN_BOOL(out, result);
}

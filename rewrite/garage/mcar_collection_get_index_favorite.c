/* GT PSP EBOOT 0x0001a9c4 - MCarCollection.getIndexFavorite. */
#include "gtgarage.h"

void mcar_collection_get_index_favorite(GtHValue *out, GtAdhocContext *ctx, s32 argc,
                                        GT_PTR32(GtHObject) *argv)
{
    GtCarCollectionData *c;
    u64 code;
    u32 colour;
    s32 kind;
    s32 index;

    GT_CAR_COLLECTION_CORE(c, ctx);
    kind = car_collection_parse_car_arg(c, argc, argv, &code, &colour);
    (void)kind;
    if ((u32)code == 0xffffffffu && (u32)(code >> 32) == 0xffffffffu) {
        GT_RETURN_BOOL(out, 0);
        return;
    }
    index = car_collection_find_favorite(c, 0, (u32)code, (u32)(code >> 32), colour);
    GT_RETURN_INT(out, index);
}

/* GT PSP EBOOT 0x00019538 - MCarCollection.hasCar. */
#include "gtgarage.h"

void mcar_collection_has_car(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtCarCollectionData *c;
    u64 code;
    u32 colour;
    s32 kind;
    s32 count;

    if (argc <= 0)
        return;
    GT_CAR_COLLECTION_CORE(c, ctx);
    kind = car_collection_parse_car_arg(c, argc, argv, &code, &colour);
    if ((u32)code == 0xffffffffu && (u32)(code >> 32) == 0xffffffffu) {
        GT_RETURN_BOOL(out, 0);
        return;
    }
    if (kind == 1)
        count = (s32)car_collection_car_total(c, 0, (u32)code, (u32)(code >> 32));
    else if (kind == 2)
        count = (s32)car_collection_record_count_at(c, 0, (u32)code, (u32)(code >> 32), colour);
    else
        count = 0;
    GT_RETURN_BOOL(out, count > 0);
}

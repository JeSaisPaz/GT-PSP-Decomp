/* GT PSP EBOOT 0x00018dc4 - MCarCollection.addCar. */
#include "gtgarage.h"

void mcar_collection_add_car(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtCarCollectionData *c;
    u64 code;
    u32 colour;
    s32 kind;
    u32 added;
    u32 a1;

    if (argc <= 0)
        return;
    GT_CAR_COLLECTION_CORE(c, ctx);
    kind = car_collection_parse_car_arg(c, argc, argv, &code, &colour);
    (void)kind;
    a1 = gt_capture_arg1();
    if ((u32)code == 0xffffffffu && (u32)(code >> 32) == 0xffffffffu) {
        GT_RETURN_BOOL(out, 0);
        return;
    }
    added = car_collection_add_owned(c, a1, (u32)code, (u32)(code >> 32), colour);
    car_collection_add_newly(c, added, (u32)code, (u32)(code >> 32), colour);
    GT_RETURN_BOOL(out, added);
}

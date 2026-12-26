/* GT PSP EBOOT 0x00019004 - MCarCollection.rideCar. */
#include "gtgarage.h"

void mcar_collection_ride_car(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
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
    (void)kind;
    if ((u32)code == 0xffffffffu && (u32)(code >> 32) == 0xffffffffu) {
        c->riding_code_low = 0xffffffffu;
        c->riding_code_high = 0xffffffffu;
        c->riding_colour = colour;
        GT_RETURN_BOOL(out, 0);
        return;
    }
    count = (s32)car_collection_record_count_at(c, 0, (u32)code, (u32)(code >> 32), colour);
    if (count < 1) {
        GT_RETURN_BOOL(out, 0);
        return;
    }
    c->riding_code_low = (u32)code;
    c->riding_code_high = (u32)(code >> 32);
    c->riding_colour = colour;
    car_collection_add_recent(c, colour, (u32)code, (u32)(code >> 32), colour);
    GT_RETURN_BOOL(out, 1);
}

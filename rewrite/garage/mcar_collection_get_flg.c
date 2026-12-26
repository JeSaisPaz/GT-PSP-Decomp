/* GT PSP EBOOT 0x0001918c - MCarCollection.getFlg. */
#include "gtgarage.h"

void mcar_collection_get_flg(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtCarCollectionData *c;
    u64 code;
    u32 colour;
    s32 kind;
    GtHObject *arg;
    u32 bit;
    u32 value;

    if (argc <= 1)
        return;
    GT_CAR_COLLECTION_CORE(c, ctx);
    kind = car_collection_parse_car_arg(c, argc, argv, &code, &colour);
    if ((u32)code == 0xffffffffu && (u32)(code >> 32) == 0xffffffffu) {
        GT_RETURN_BOOL(out, 0);
        return;
    }
    arg = GT_LOAD_P(GtHObject, argv[kind]);
    if (arg == 0)
        gt_hvalue_throw(s_HObject_00494efc);
    bit = (u32)GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, arg->vtbl)->to_int)(arg);
    value = car_collection_get_riding_flag(c, 0, (u32)code, (u32)(code >> 32), colour, bit);
    GT_RETURN_BOOL(out, value);
}

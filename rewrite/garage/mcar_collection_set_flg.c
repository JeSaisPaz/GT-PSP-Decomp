/* GT PSP EBOOT 0x000192ec - MCarCollection.setFlg. */
#include "gtgarage.h"

void mcar_collection_set_flg(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtCarCollectionData *c;
    u64 code;
    u32 colour;
    s32 kind;
    GtHObject *arg;
    s32 bit;
    s32 value;

    if (argc <= 2)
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
    bit = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, arg->vtbl)->to_int)(arg);
    arg = GT_LOAD_P(GtHObject, argv[kind + 1]);
    if (arg == 0)
        gt_hvalue_throw(s_HObject_00494efc);
    value = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_bool, GT_LOAD_P(const GtHObjectVtbl, arg->vtbl)->to_bool)(arg);
    (void)bit;
    (void)value;
    (void)car_collection_record_code(c, colour, (u32)code, (u32)(code >> 32));
}

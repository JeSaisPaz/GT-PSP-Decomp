/* GT PSP EBOOT 0x0001b0d8 - MCarCollection money attribute. */
#include "gtgarage.h"

void mcar_collection_diff_money(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtCarCollectionData *c;
    GtHObject *arg;
    GtHValue tmp;

    GT_CAR_COLLECTION_CORE(c, ctx);
    if (argc > 0) {
        arg = GT_LOAD_P(GtHObject, argv[0]);
        if (arg == 0)
            gt_hvalue_throw(s_HObject_00494efc);
        {
            u64 v = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_long, GT_LOAD_P(const GtHObjectVtbl, arg->vtbl)->to_long)(arg);
            c->unk_18 = (u32)v;
            c->unk_1c = (u32)(v >> 32);
        }
        return;
    }
    FUN_00259ee8(&tmp, &tmp, c->unk_18, c->unk_1c);
    gt_hvalue_assign(out, GT_LOAD_P(GtHObject, tmp.object));
    gt_hvalue_release(&tmp);
}

/* GT PSP EBOOT 0x00222c38 - MMisc.GetMoneyString native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mmisc_get_money_string(GT_PTR32(GtAdhocObject) *result, s32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    char buffer[0x40];
    GtAdhocObject *arg;
    u64 amount;

    if (argc <= 0)
        return;
    arg = GT_LOAD_P(GtAdhocObject, argv[0]);
    if (arg == 0)
        gt_assert_fail(s_HObject_004a72d8);
    amount = GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_long, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_long)(arg);
    gt_money_string_002ba53c((u32) amount, (u32) (amount >> 32), buffer, 0x40);
    gt_adhoc_return_text(result, buffer);
}

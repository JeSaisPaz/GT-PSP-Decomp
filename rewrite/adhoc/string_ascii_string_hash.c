/* GT PSP EBOOT 0x002488d8 - pdistd.AsciiStringHash native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_string_ascii_string_hash(GT_PTR32(GtAdhocObject) *result, s32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *arg;
    GtAdhocString *text GT_SLOT_INIT;
    u64 hash;
    u8 tmp[16];

    if (argc <= 0)
        return;
    arg = GT_LOAD_P(GtAdhocObject, argv[0]);
    if (arg == 0)
        gt_assert_fail(s_HObject_004aad38);
    text = 0;
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_string, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_string)((GT_PTR32(GtAdhocString) *) &text, arg);
    hash = gt_ascii_string_hash_00318e38(text);
    gt_ad_hoc_return_long(result, 0, (u32)hash, (u32)(hash >> 32));
    gt_string_drop_cow(text, tmp);
}

/* GT PSP EBOOT 0x00268e98 - String.toULong native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_string_to_ulong(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                           u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *object;
    GtAdhocObject *string GT_SLOT_INIT;
    GtAdhocObject *arg;
    GtAdhocObject *value GT_SLOT_INIT;
    s32 base;
    u64 parsed;

    if (argc == 0u) {
        object = GT_LOAD_P(GtAdhocObject, *self);
        if (object == 0)
            gt_assert_fail(s_HObject_004ac6b8);
        parsed = GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_ulong, GT_LOAD_P(const GtAdhocValueVtbl, object->vtbl)->to_ulong)(object);
        value = 0;
        gt_value_new_ulong((GT_PTR32(GtAdhocObject) *) &value, self, (u32)parsed, (u32)(parsed >> 32));
        gt_ad_hoc_hand_back(result, value);
    } else if (argc == 1u) {
        string = 0;
        adhoc_as_class_00268410(&string, self);
        if (string == 0)
            gt_assert_fail(s_HString_004ac754);
        arg = GT_LOAD_P(GtAdhocObject, argv[0]);
        if (arg == 0)
            gt_assert_fail(s_HObject_004ac6b8);
        base = GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_int, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_int)(arg);
        parsed = gt_string_to_ulong_base_00267fbc(string, base);
        value = 0;
        gt_value_new_ulong((GT_PTR32(GtAdhocObject) *) &value, self, (u32)parsed, (u32)(parsed >> 32));
        gt_ad_hoc_hand_back(result, value);
        gt_holder_release(&string);
    }
}

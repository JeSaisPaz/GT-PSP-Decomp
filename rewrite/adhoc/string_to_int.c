/* GT PSP EBOOT 0x00268b30 - String.toInt native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_string_to_int(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                         u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *object;
    GtAdhocObject *string GT_SLOT_INIT;
    GtAdhocObject *arg;
    s32 base;
    s32 value;

    if (argc == 0u) {
        object = GT_LOAD_P(GtAdhocObject, *self);
        if (object == 0)
            gt_assert_fail(s_HObject_004ac6b8);
        gt_ad_hoc_return_int(result, (u32)GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_int, GT_LOAD_P(const GtAdhocValueVtbl, object->vtbl)->to_int)(object));
    } else if (argc == 1u) {
        string = 0;
        adhoc_as_class_00268410(&string, self);
        if (string == 0)
            gt_assert_fail(s_HString_004ac754);
        arg = GT_LOAD_P(GtAdhocObject, argv[0]);
        if (arg == 0)
            gt_assert_fail(s_HObject_004ac6b8);
        base = GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_int, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_int)(arg);
        value = gt_string_to_int_base_00268228(string, base);
        gt_ad_hoc_return_int(result, (u32)value);
        gt_holder_release(&string);
    }
}

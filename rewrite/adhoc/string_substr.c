/* GT PSP EBOOT 0x0026a0dc - String.substr native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_string_substr(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                         u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *object;
    GtAdhocObject *arg;
    GtAdhocObject *unused GT_SLOT_INIT;
    GtAdhocObject *value GT_SLOT_INIT;
    GtAdhocString *text GT_SLOT_INIT;
    GtAdhocString *part GT_SLOT_INIT;
    u32 pos;
    u32 count;
    u8 tmp[16];

    if (argc == 0u) {
        unused = 0;
        adhoc_as_class_00268410(&unused, self);
        value = 0;
        adhoc_as_class_00268410(&value, self);
        if (result != (GT_PTR32(GtAdhocObject) *) &value)
            gt_holder_assign(result, value);
        gt_holder_release(&value);
        gt_holder_release(&unused);
        return;
    }
    object = GT_LOAD_P(GtAdhocObject, *self);
    if (object == 0)
        gt_assert_fail(s_HObject_004ac6b8);
    text = 0;
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_string, GT_LOAD_P(const GtAdhocValueVtbl, object->vtbl)->to_string)((GT_PTR32(GtAdhocString) *) &text, object);
    arg = GT_LOAD_P(GtAdhocObject, argv[0]);
    if (arg == 0)
        gt_assert_fail(s_HObject_004ac6b8);
    pos = (u32)GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_int, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_int)(arg);
    if (argc == 1u) {
        if (GT_STRING_LEN(text) < pos)
            gt_throw_out_of_range_00356edc(s_basic_string__substr_004ac7a8);
        part = 0;
        gt_string_substr_0038996c((GT_PTR32(GtAdhocString) *) &part, (GT_PTR32(GtAdhocString) *) &text, pos, 0xFFFFFFFFu);
        value = 0;
        gt_new_string_object_002692d4((GT_PTR32(GtAdhocObject) *) &value, (GT_PTR32(GtAdhocString) *) &part);
        if (result != (GT_PTR32(GtAdhocObject) *) &value)
            gt_holder_assign(result, value);
        gt_holder_release(&value);
        gt_string_drop_cow(part, tmp);
        gt_string_drop_cow(text, tmp);
    } else {
        arg = GT_LOAD_P(GtAdhocObject, argv[1]);
        if (arg == 0)
            gt_assert_fail(s_HObject_004ac6b8);
        count = (u32)GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_int, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_int)(arg);
        if (GT_STRING_LEN(text) < pos)
            gt_throw_out_of_range_00356edc(s_basic_string__substr_004ac7a8);
        part = 0;
        gt_string_substr_0038996c((GT_PTR32(GtAdhocString) *) &part, (GT_PTR32(GtAdhocString) *) &text, pos, count);
        value = 0;
        gt_new_string_object_002692d4((GT_PTR32(GtAdhocObject) *) &value, (GT_PTR32(GtAdhocString) *) &part);
        if (result != (GT_PTR32(GtAdhocObject) *) &value)
            gt_holder_assign(result, value);
        gt_holder_release(&value);
        gt_string_drop_cow(part, tmp);
        gt_string_drop_cow(text, tmp);
    }
}

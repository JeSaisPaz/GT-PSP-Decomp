/* GT PSP EBOOT 0x0002C100 - morganizer_get_entry_country. */
#include "race.h"

void morganizer_get_entry_country(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    GtHValue string;
    GtHValue value;
    OrganizerHandle *h;
    const char *text;
    u8 tag = 0;
    s32 entry;

    if (argc <= 0)
        return;
    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    entry = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[0]));
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    text = organizer_entry_country_0005a54c(h, entry);
    gt_hvalue_release(&self);
    if (text == 0) {
        gt_holder_copy_00272aac(&result, &DAT_004f2ed8);
        if (out != &result)
            gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
        gt_hvalue_release(&result);
    }
    else {
        gt_hstring_new(&string, text, &tag);
        gt_hvalue_from_string(&value, &string);
        if (out != &value)
            gt_hvalue_assign(out, GT_LOAD_P(GtHObject, value.object));
        gt_hvalue_release(&value);
        gt_hstring_release_object(GT_LOAD_P(GtHObject, string.object), &tag);
    }
}

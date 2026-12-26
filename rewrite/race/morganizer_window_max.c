/* GT PSP EBOOT 0x0002AB50 - morganizer_window_max. */
#include "race.h"

void morganizer_window_max(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    OrganizerHandle *h;
    s32 value;

    if (argc < 1) {
        adhoc_as_class_000257a8(&self, ctx);
        if (GT_LOAD_P(GtHObject, self.object) == 0)
            gt_hvalue_throw(s_MOrganizer_004962f8);
        h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
        gt_hvalue_release(&self);
        value = (s32)organizer_window_max(h);
        gt_hvalue_new_int(&result, value);
        if (out != &result)
            gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
        gt_hvalue_release(&result);
    }
    else {
        adhoc_as_class_000257a8(&self, ctx);
        if (GT_LOAD_P(GtHObject, self.object) == 0)
            gt_hvalue_throw(s_MOrganizer_004962f8);
        h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
        gt_hvalue_release(&self);
        if (GT_LOAD_P(GtHObject, argv[0]) == 0)
            gt_hvalue_throw(s_HObject_004962b4);
        value = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[0]));
        organizer_set_window_max(h, value);
    }
}

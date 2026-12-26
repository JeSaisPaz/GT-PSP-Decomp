/* GT PSP EBOOT 0x0002AC60 - morganizer_race_display_window_num. */
#include "race.h"

void morganizer_race_display_window_num(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    OrganizerHandle *h;
    RaceDisplayData *display;
    s32 window;

    if (argc <= 0) {
        adhoc_as_class_000257a8(&self, ctx);
        if (GT_LOAD_P(GtHObject, self.object) == 0)
            gt_hvalue_throw(s_MOrganizer_004962f8);
        h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
        gt_hvalue_release(&self);
        display = organizer_race_display_base_0005ae4c(h);
        window = race_display_window_0008f674(display);
        gt_hvalue_new_int(&result, window);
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
        display = organizer_race_display_0005ae58(h);
        if (GT_LOAD_P(GtHObject, argv[0]) == 0)
            gt_hvalue_throw(s_HObject_004962b4);
        window = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[0]));
        race_display_set_window_0008f67c(display, (u8)window);
    }
}

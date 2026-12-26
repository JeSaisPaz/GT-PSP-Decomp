/* GT PSP EBOOT 0x00027AD4 - morganizer_set_race_display_target. */
#include "race.h"

void morganizer_set_race_display_target(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    OrganizerHandle *h;
    RaceDisplayData *display;
    s32 target;
    s32 value;

    (void)out;
    if (argc <= 1)
        return;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    display = organizer_race_display_0005ae58(h);
    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    target = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[0]));
    if (GT_LOAD_P(GtHObject, argv[1]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    value = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[1])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[1]));
    race_display_set_target_0008f68c(display, target, value);
}

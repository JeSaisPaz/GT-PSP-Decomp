/* GT PSP EBOOT 0x000275AC - morganizer_replace_next_grid_with_sort. */
#include "race.h"

void morganizer_replace_next_grid_with_sort(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue param;
    OrganizerHandle *h;
    RaceParameterHandle *source = 0;
    s32 sort;

    (void)out;
    if (argc <= 1)
        return;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    if (GT_LOAD_P(GtHObject, argv[0]) != 0) {
        adhoc_as_class_00043008(&param, argv);
        if (GT_LOAD_P(GtHObject, param.object) == 0)
            gt_hvalue_throw(s_MRaceParameter_0049630c);
        source = core_accessors_00042e50((MRaceParameter *)GT_LOAD_P(GtHObject, param.object));
        gt_hvalue_release(&param);
    }
    if (GT_LOAD_P(GtHObject, argv[1]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    sort = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[1])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[1]));
    organizer_replace_next_grid_0005b844(h, source, sort);
}

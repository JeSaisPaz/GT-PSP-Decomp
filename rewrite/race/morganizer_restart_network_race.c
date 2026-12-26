/* GT PSP EBOOT 0x0002CBFC - morganizer_restart_network_race. */
#include "race.h"

u32 morganizer_restart_network_race(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue param;
    GtHValue result;
    OrganizerHandle *h;
    RaceParameterHandle *source;
    s32 flag = 0;
    u32 ok;

    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    if (argc >= 2) {
        if (GT_LOAD_P(GtHObject, argv[1]) == 0)
            gt_hvalue_throw(s_HObject_004962b4);
        flag = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[1])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[1]));
    }
    if (argc > 0 && GT_LOAD_P(GtHObject, argv[0]) != 0) {
        adhoc_as_class_00043008(&param, argv);
        if (GT_LOAD_P(GtHObject, param.object) == 0)
            gt_hvalue_throw(s_MRaceParameter_0049630c);
        source = core_accessors_00042e50((MRaceParameter *)GT_LOAD_P(GtHObject, param.object));
        ok = organizer_restart_network_race_0005c500(h, source, 0, flag != 0);
        gt_hvalue_release(&param);
    }
    else {
        ok = organizer_restart_network_race_0005c500(h, 0, 1, flag != 0);
    }
    gt_hvalue_new_int(&result, ok != 0); /* an integer object, not a boolean */
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    return gt_hvalue_release(&result);
}

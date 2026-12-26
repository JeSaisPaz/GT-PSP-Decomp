/* GT PSP EBOOT 0x0002807C - morganizer_get_pilot_in_vehicle. */
#include "race.h"

void morganizer_get_pilot_in_vehicle(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    OrganizerHandle *h;
    RaceState *state;
    s32 entry;
    u32 enabled = 1;

    (void)out;
    if (argc <= 0)
        return;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    state = core_accessors_0005adf8(h);
    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    entry = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[0]));
    if (argc > 1) {
        if (GT_LOAD_P(GtHObject, argv[1]) == 0)
            gt_hvalue_throw(s_HObject_004962b4);
        enabled = (u32)GT_LOAD_FN(GtFn_GtHObjectVtbl_to_bool, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[1])->vtbl)->to_bool)(GT_LOAD_P(GtHObject, argv[1]));
    }
    race_state_set_pilot_in_vehicle_000d2928(state, entry, enabled);
}

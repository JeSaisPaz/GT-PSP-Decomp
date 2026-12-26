/* GT PSP EBOOT 0x0002B97C - morganizer_start_race_request. */
#include "race.h"

u32 morganizer_start_race_request(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    OrganizerHandle *h;
    RaceState *state;
    s32 entry = -1;

    if (argc == 1) {
        if (GT_LOAD_P(GtHObject, argv[0]) == 0)
            gt_hvalue_throw(s_HObject_004962b4);
        entry = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[0]));
    }
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    state = core_accessors_0005adf8(h);
    gt_hvalue_new_bool_00293a6c(&result, (u8)race_state_start_race_request_000d3794(state, entry));
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    gt_hvalue_release(&result);
    return gt_hvalue_release(&self);
}

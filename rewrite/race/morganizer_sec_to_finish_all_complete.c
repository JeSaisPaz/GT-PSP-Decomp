/* GT PSP EBOOT 0x0002F1F4 - morganizer_sec_to_finish_all_complete. */
#include "race.h"

void morganizer_sec_to_finish_all_complete(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    OrganizerHandle *h;
    RaceState *state;
    float seconds;

    if (argc <= 0) {
        adhoc_as_class_000257a8(&self, ctx);
        if (GT_LOAD_P(GtHObject, self.object) == 0)
            gt_hvalue_throw(s_MOrganizer_004962f8);
        h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
        gt_hvalue_release(&self);
        state = organizer_state_0005adec(h);
        seconds = (float)state->sec_to_finish_all_ms / 1000.0f;
        gt_hvalue_new_float(&result, seconds);
        if (out != &result)
            gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
        gt_hvalue_release(&result);
    }
    else {
        if (GT_LOAD_P(GtHObject, argv[0]) == 0)
            gt_hvalue_throw(s_HObject_004962b4);
        seconds = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_float, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_float)(GT_LOAD_P(GtHObject, argv[0]));
        adhoc_as_class_000257a8(&self, ctx);
        if (GT_LOAD_P(GtHObject, self.object) == 0)
            gt_hvalue_throw(s_MOrganizer_004962f8);
        h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
        gt_hvalue_release(&self);
        state = core_accessors_0005adf8(h);
        state->sec_to_finish_all_ms = (s32)(seconds * 1000.0f);
    }
}

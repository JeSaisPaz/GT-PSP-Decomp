/* GT PSP EBOOT 0x00020BC0 - mrace_operator_clear_personal_status. */
#include "race.h"

u32 mrace_operator_clear_personal_status(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    RaceOperatorHandle *h;

    (void)out;
    (void)argc;
    (void)argv;
    adhoc_as_class_000208e4(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MRaceOperator_00495b4c);
    h = GT_LOAD_P(RaceOperatorHandle, ((MRaceOperator *)GT_LOAD_P(GtHObject, self.object))->handle);
    gt_hvalue_release(&self);
    return race_operator_clear_personal_status_00057be8(h);
}

/* GT PSP EBOOT 0x00020B20 - mrace_operator_writeback_account_parameters. */
#include "race.h"

void mrace_operator_writeback_account_parameters(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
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
    race_operator_writeback_account_parameters_000582c8(h);
}

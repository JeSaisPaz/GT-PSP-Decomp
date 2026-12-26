/* GT PSP EBOOT 0x000246B8 - mrace_operator_gadget_condition. */
#include "race.h"

u32 mrace_operator_gadget_condition(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    GtHValue condition;
    RaceOperatorHandle *h;
    void *condition_data;

    adhoc_as_class_000208e4(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MRaceOperator_00495b4c);
    h = GT_LOAD_P(RaceOperatorHandle, ((MRaceOperator *)GT_LOAD_P(GtHObject, self.object))->handle);
    gt_hvalue_release(&self);
    if (argc == 0) {
        gt_hvalue_new_mgadget_condition_00041694(&result, race_operator_gadget_condition(h));
        if (out != &result)
            gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
        return gt_hvalue_release(&result);
    } else {
        mgadget_condition_from_arg_000407e8(&condition, argv);
        if (GT_LOAD_P(GtHObject, condition.object) == 0)
            gt_hvalue_throw(s_MGadgetCondition_004961d4);
        condition_data = mgadget_condition_data_00040634(GT_LOAD_P(GtHObject, condition.object));
        race_operator_set_gadget_condition(h, condition_data);
        return gt_hvalue_release(&condition);
    }
}

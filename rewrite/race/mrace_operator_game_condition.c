/* GT PSP EBOOT 0x000245AC - mrace_operator_game_condition. */
#include "race.h"

u32 mrace_operator_game_condition(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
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
        gt_hvalue_new_mgame_condition_0004242c(&result, race_operator_game_condition(h));
        if (out != &result)
            gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
        return gt_hvalue_release(&result);
    } else {
        mgame_condition_from_arg_000418d0(&condition, argv);
        if (GT_LOAD_P(GtHObject, condition.object) == 0)
            gt_hvalue_throw(s_MGameCondition_004961c4);
        condition_data = mgame_condition_data_00041798(GT_LOAD_P(GtHObject, condition.object));
        race_operator_set_game_condition(h, condition_data);
        return gt_hvalue_release(&condition);
    }
}

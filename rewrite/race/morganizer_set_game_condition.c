/* GT PSP EBOOT 0x00025B94 - morganizer_set_game_condition. */
#include "race.h"

void morganizer_set_game_condition(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue condition;
    OrganizerHandle *h;
    void *condition_data;

    (void)out;
    if (argc < 1)
        return;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    mgame_condition_from_arg_000418d0(&condition, argv);
    if (GT_LOAD_P(GtHObject, condition.object) == 0)
        gt_hvalue_throw(s_MGameCondition_0049631c);
    condition_data = mgame_condition_data_00041798(GT_LOAD_P(GtHObject, condition.object));
    organizer_set_game_condition_0005ae1c(h, condition_data);
    gt_hvalue_release(&condition);
}

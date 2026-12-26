/* GT PSP EBOOT 0x00023F50 - mrace_operator_get_memory_assign_with_ghost. */
#include "race.h"

u32 mrace_operator_get_memory_assign_with_ghost(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue class_value;
    GtHValue result;
    RaceOperatorHandle *h;
    RaceOperatorMemoryAssign *assign;
    volatile u8 frame_pad[0x10];   /* matches the original 0x30 stack frame; the callee records the caller sp */

    frame_pad[0] = 0;
    (void)frame_pad[0];
    (void)argc;
    (void)argv;
    adhoc_as_class_000208e4(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MRaceOperator_00495b4c);
    h = GT_LOAD_P(RaceOperatorHandle, ((MRaceOperator *)GT_LOAD_P(GtHObject, self.object))->handle);
    gt_hvalue_release(&self);
    assign = race_operator_get_memory_assign_with_ghost(h);
    st_structure_seed_00020774(&class_value);
    if (GT_LOAD_P(GtHObject, class_value.object) == 0)
        gt_hvalue_throw(s_STStructure_004961a8);
    st_structure_new_0024eab8(&result, GT_LOAD_P(GtHObject, class_value.object), assign, -1, 0, 0);
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    gt_hvalue_release(&result);
    return gt_hvalue_release(&class_value);
}

/* GT PSP EBOOT 0x0025dd78 - current instruction index in the frame code. */
#include "adhoc.h"

s32 adhoc_jump_index(GtAdhocThread *f)
{
    GtAdhocInst *inst;

    if (GT_LOAD_P(GtAdhocCode, f->code) == 0)
        return 0;
    inst = GT_LOAD_P(GtAdhocInst, GT_LOAD_P(GtAdhocCode, f->code)->inst);
    if (inst == 0)
        gt_assert_fail(s_HInst_004ac2a4);
    return (s32)(GT_LOAD_P(GT_PTR32(GtAdhocInstr), f->pc) - GT_LOAD_P(GT_PTR32(GtAdhocInstr), inst->instr_begin));
}

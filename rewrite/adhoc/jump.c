/* GT PSP EBOOT 0x0025ddd4 - set the frame instruction pointer to an index. */
#include "adhoc.h"

void adhoc_jump(GtAdhocThread *f, u32 target_index)
{
    GtAdhocInst *inst;

    if (GT_LOAD_P(GtAdhocCode, f->code) == 0) {
        GT_STORE_P(f->pc , 0);
        return;
    }
    inst = GT_LOAD_P(GtAdhocInst, GT_LOAD_P(GtAdhocCode, f->code)->inst);
    if (inst == 0)
        gt_assert_fail(s_HInst_004ac2a4);
    GT_STORE_P(f->pc , GT_LOAD_P(GT_PTR32(GtAdhocInstr), inst->instr_begin) + target_index);
}

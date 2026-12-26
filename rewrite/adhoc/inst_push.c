/* GT PSP EBOOT 0x0028c7cc - append one instruction pointer to HInst's vector. */
#include "adhoc.h"

u32 adhoc_inst_push(GtAdhocCode *self, GtAdhocInstr *instr)
{
    GtAdhocInst *inst;
    GT_PTR32(GtAdhocInstr) *old_end;
    GT_PTR32(GtAdhocInstr) *pos;
    GT_PTR32(GtAdhocInstr) *begin;

    inst = GT_LOAD_P(GtAdhocInst, self->inst);
    if (inst == 0)
        gt_assert_fail("HInst");
    begin = GT_LOAD_P(GT_PTR32(GtAdhocInstr), inst->instr_begin);
    old_end = GT_LOAD_P(GT_PTR32(GtAdhocInstr), inst->instr_end);
    pos = old_end;
    if (GT_LOAD_P(GT_PTR32(GtAdhocInstr), inst->instr_end) == GT_LOAD_P(GT_PTR32(GtAdhocInstr), inst->instr_cap)) {
        gt_vector_insert_instr(&inst->instr_begin, pos, &instr);
    } else {
        if (pos != 0) {
            GT_STORE_P(*pos, instr);
            GT_STORE_P(inst->instr_end , pos + 1);
        }
    }
    return (u32)((u8 *)old_end - (u8 *)begin) >> 2;
}

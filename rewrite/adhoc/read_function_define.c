/* GT PSP EBOOT 0x0025f5e0 - read FUNCTION_DEFINE symbol + child code frame. */
#include "adhoc.h"

void adhoc_read_function_define(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    GtAdhocCode *code;
    GtAdhocCode *holder GT_SLOT_INIT;
    GtAdhocCode *tmp GT_SLOT_INIT;
    GtAdhocInst *inst;
    GtAdhocSymbol *sym;

    adhoc_read_symbol_operand(instr, reader);
    code = (GtAdhocCode *)gt_alloc(0x34, 4);
    adhoc_hcode_ctor(code, reader->version);
    holder = code;
    gt_holder_copy_thunk2(&tmp, &holder);
    gt_holder_assign(&instr->operands[1], tmp);
    gt_holder_release(&tmp);
    code = GT_LOAD_P(GtAdhocCode, instr->operands[1].code);
    if (code == 0)
        gt_assert_fail("HCode");
    adhoc_codeframe_parse(code, reader);
    inst = GT_LOAD_P(GtAdhocInst, code->inst);
    if (inst == 0)
        gt_assert_fail("HInst");
    sym = GT_LOAD_P(GtAdhocSymbol, instr->operands[0].sym);
    gt_string_assign(&inst->name, &sym->text);
    inst->line = instr->opcode_line >> 8;
}

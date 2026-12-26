/* GT PSP EBOOT 0x0025d7c4 - read VARIABLE_EVAL symbol list + index. */
/* gt-byte-format: adhoc-bytecode */
#include "adhoc.h"

void adhoc_read_variable_eval(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    gt_instr_read_symvec(instr, 0, reader);
    adhoc_read_u32(reader, &instr->operands[3].u);
}

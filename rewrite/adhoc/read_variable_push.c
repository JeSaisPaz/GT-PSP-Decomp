/* GT PSP EBOOT 0x0025d780 - read VARIABLE_PUSH symbol list + index. */
/* gt-byte-format: adhoc-bytecode */
#include "adhoc.h"

void adhoc_read_variable_push(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    gt_instr_read_symvec(instr, 0, reader);
    adhoc_read_u32(reader, &instr->operands[3].u);
}

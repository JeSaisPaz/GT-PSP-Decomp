/* GT PSP EBOOT 0x0025d6ac - read LIST_ASSIGN_OLD element count. */
/* gt-byte-format: adhoc-bytecode */
#include "adhoc.h"

void adhoc_read_list_assign_old(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    adhoc_read_u32(reader, &instr->operands[0].u);
}

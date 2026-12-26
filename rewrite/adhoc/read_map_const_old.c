/* GT PSP EBOOT 0x0025d810 - read MAP_CONST_OLD entry count. */
/* gt-byte-format: adhoc-bytecode */
#include "adhoc.h"

void adhoc_read_map_const_old(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    adhoc_read_u32(reader, &instr->operands[0].u);
}

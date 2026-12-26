/* GT PSP EBOOT 0x0025d800 - read SOURCE_FILE symbol name. */
#include "adhoc.h"

void adhoc_read_source_file(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    adhoc_read_symbol(reader, &instr->operands[0].str);
}

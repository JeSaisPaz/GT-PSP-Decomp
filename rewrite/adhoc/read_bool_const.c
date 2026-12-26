/* GT PSP EBOOT 0x0025d9b8 - read BOOL_CONST boolean byte. */
#include "adhoc.h"

GtAdhocReader *adhoc_read_bool_const(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    return adhoc_read_bool(reader, (u8 *)(void *)&instr->operands[0]);
}

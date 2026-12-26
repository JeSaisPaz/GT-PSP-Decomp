/* GT PSP EBOOT 0x0025d91c - read SET_STATE state mode byte. */
#include "adhoc.h"

void adhoc_read_set_state(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    instr->operands[0].u = adhoc_read_u8_raw(reader);
}

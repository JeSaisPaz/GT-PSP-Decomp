/* GT PSP EBOOT 0x0025d714 - read SET_STATE_OLD state mode byte. */
#include "adhoc.h"

void adhoc_read_set_state_old(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    instr->operands[0].u = adhoc_read_u8_raw(reader);
}

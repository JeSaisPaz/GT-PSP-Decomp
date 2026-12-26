/* GT PSP EBOOT 0x0025d768 - read TRY_CATCH handler instruction index. */
#include "adhoc.h"

void adhoc_read_try_catch(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    adhoc_read_u32_s(reader, &instr->operands[0].u);
}

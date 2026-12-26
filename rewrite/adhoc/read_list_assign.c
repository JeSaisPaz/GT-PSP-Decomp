/* GT PSP EBOOT 0x0025d838 - read LIST_ASSIGN count and v12 has-rest flag. */
/* gt-byte-format: adhoc-bytecode */
#include "adhoc.h"

void adhoc_read_list_assign(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    adhoc_read_u32(reader, &instr->operands[0].u);
    if ((s32)reader->version > 11)
        *(u8 *)(void *)&instr->operands[1] = (u8)(adhoc_read_u8_raw(reader) == 1);
}

/* GT PSP EBOOT 0x0025d968 - read ULONG_CONST 64-bit value. */
#include "adhoc.h"

void adhoc_read_ulong_const(GtAdhocInstr *instr, GtAdhocReader *reader)
{
#ifdef GT_ADHOC_32BIT_LAYOUT
    adhoc_read_u64_r(reader, (u64 *)(void *)&instr->operands[0]);
#else
    u64 value;

    adhoc_read_u64_r(reader, &value);
    instr->operands[0].u = (u32)value;
    instr->operands[1].u = (u32)(value >> 32);
#endif
}

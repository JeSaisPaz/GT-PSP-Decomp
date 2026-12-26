/* GT PSP EBOOT 0x0025d778 - read UNDEF symbol list. */
#include "adhoc.h"

void adhoc_read_undef(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    gt_instr_read_symvec(instr, 0, reader);
}

/* GT PSP EBOOT 0x0025d6dc - read MODULE_DEFINE symbol list. */
#include "adhoc.h"

void adhoc_read_module_define(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    gt_instr_read_symvec(instr, 0, reader);
}

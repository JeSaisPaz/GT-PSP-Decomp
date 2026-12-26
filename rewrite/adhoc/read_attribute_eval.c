/* GT PSP EBOOT 0x0025d7bc - read ATTRIBUTE_EVAL symbol list. */
#include "adhoc.h"

void adhoc_read_attribute_eval(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    gt_instr_read_symvec(instr, 0, reader);
}

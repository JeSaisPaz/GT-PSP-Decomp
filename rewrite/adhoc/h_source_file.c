/* GT PSP EBOOT 0x0041bb04 - SOURCE_FILE handler. */
#include "adhoc.h"

void adhoc_exec_source_file(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GT_STORE_P(f->field_14 , GT_LOAD_P(GtAdhocString, instr->operands[0].str));
}

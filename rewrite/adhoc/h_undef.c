/* GT PSP EBOOT 0x0041b830 - UNDEF handler. */
#include "adhoc.h"

void adhoc_exec_undef(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GtAdhocObject *scope;

    scope = adhoc_frame_get_scope(f);
    gt_module_undefine(scope, (GtAdhocSymbolVec *)(void *)&instr->operands[0]);
}

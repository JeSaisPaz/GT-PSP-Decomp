/* GT PSP EBOOT 0x0041f3c0 - TRY_CATCH handler. */
#include "adhoc.h"

void adhoc_exec_try_catch(GtAdhocInstr *instr, GtAdhocThread *f)
{
    (void)adhoc_try_push(f, instr->operands[0].u);
}

/* GT PSP EBOOT 0x000ae6b4 - true tail call to 0x000ae60c. */
#include "r2_rem_ops.h"

void r2_rem_000ae6b4_op(GenTailObj_000ae6b4 *value)
{
    (void)value;
    r2_tailcallee_000ae6b4_000ae60c((u32)(value->f_4));
    return;
}

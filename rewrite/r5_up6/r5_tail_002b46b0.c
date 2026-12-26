/* GT PSP EBOOT 0x002b46b0 - true tail call to 0x002cdbcc. */
#include "r5_up6.h"

void r5_tail_002b46b0(GenTailObj_002b46b0 *value)
{
    (void)value;
    r5_tailcallee_002b46b0_002cdbcc(value->f_0);
    return;
}

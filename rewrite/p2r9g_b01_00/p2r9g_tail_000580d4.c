/* GT PSP EBOOT 0x000580d4 - true tail call to 0x00060a74. */
#include "p2r9g_b01_00.h"

void p2r9g_tail_000580d4(GenTailObj_000580d4 *value)
{
    (void)value;
    p2r9g_tailcallee_000580d4_00060a74(value->f_4);
    return;
}

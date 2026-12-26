/* GT PSP EBOOT 0x001cbe60 - true tail call to 0x001cbccc. */
#include "p2r9g_b07_00.h"

u32 p2r9g_tail_001cbe60(GenTailObj_001cbe60 *value)
{
    (void)value;
    return p2r9g_tailcallee_001cbe60_001cbccc(value, value->f_198);
}

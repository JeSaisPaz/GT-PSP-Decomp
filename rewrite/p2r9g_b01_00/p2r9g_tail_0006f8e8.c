/* GT PSP EBOOT 0x0006f8e8 - true tail call to 0x0006f7ec. */
#include "p2r9g_b01_00.h"

void p2r9g_tail_0006f8e8(GenTailObj_0006f8e8 *value, u32 value2, void *value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    p2r9g_tailcallee_0006f8e8_0006f7ec(value->f_c, value2, value3);
    return;
}

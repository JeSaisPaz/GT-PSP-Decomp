/* GT PSP EBOOT 0x00284de8 - true tail call to 0x00284da4. */
#include "r5_up32.h"

void r5_tail_00284de8(void *value)
{
    (void)value;
    r5_tailcallee_00284de8_00284da4(value);
    return;
}

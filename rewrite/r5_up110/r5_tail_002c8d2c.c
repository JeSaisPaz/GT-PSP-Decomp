/* GT PSP EBOOT 0x002c8d2c - true tail call to 0x002c8cb4. */
#include "r5_up110.h"

void r5_tail_002c8d2c(u32 source)
{
    (void)source;
    r5_tailcallee_002c8d2c_002c8cb4(source);
    return;
}

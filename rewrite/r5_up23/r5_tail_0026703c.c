/* GT PSP EBOOT 0x0026703c - true tail call to 0x00266fbc. */
#include "r5_up23.h"

void r5_tail_0026703c(u32 source)
{
    (void)source;
    r5_tailcallee_0026703c_00266fbc(source);
    return;
}

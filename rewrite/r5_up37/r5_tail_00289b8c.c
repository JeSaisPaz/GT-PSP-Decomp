/* GT PSP EBOOT 0x00289b8c - true tail call to 0x00289ab4. */
#include "r5_up37.h"

void r5_tail_00289b8c(u32 source, u32 input)
{
    (void)source;
    (void)input;
    r5_tailcallee_00289b8c_00289ab4(source, input, 5u);
    return;
}

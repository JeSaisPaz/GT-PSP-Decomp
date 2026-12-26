/* GT PSP EBOOT 0x002b1530 - true tail call to 0x00433c64. */
#include "r5_up88.h"

void *r5_tail_002b1530(void *source, u32 input)
{
    (void)source;
    (void)input;
    return r5_tailcallee_002b1530_00433c64(source, input);
}

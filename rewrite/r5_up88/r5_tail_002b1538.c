/* GT PSP EBOOT 0x002b1538 - true tail call to 0x00433cc0. */
#include "r5_up88.h"

void *r5_tail_002b1538(void *source, u32 input)
{
    (void)source;
    (void)input;
    return r5_tailcallee_002b1538_00433cc0(source, input);
}

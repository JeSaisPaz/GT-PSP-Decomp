/* GT PSP EBOOT 0x002b1528 - true tail call to 0x00433c38. */
#include "r5_up88.h"

void *r5_tail_002b1528(void *source, u32 input)
{
    (void)source;
    (void)input;
    return r5_tailcallee_002b1528_00433c38(source, input);
}
